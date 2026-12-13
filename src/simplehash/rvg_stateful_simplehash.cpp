#include "rvg_stateful_simplehash.hpp"
#include "rvg_simplehash.hpp"
#include "rvg_simplehash_internal.hpp"

#include <cstdint>
#include <stdexcept>

namespace rvg::stateful::simplehash {

    // 32b state-functions
    void set_dimensions(Rvg32bState &state, std::uint32_t dimensions) {
        if(dimensions == 0 || dimensions > 16)
            throw std::runtime_error("Unsupported number of dimensions");

        if(dimensions < state.dimensions)
            state.advance_policy = 1; // Reset advance policy if reducing dimensions

        state.dimensions = dimensions;
        state.effective_dims = state.dimensions;
    }
    
    void set_seed(Rvg32bState &state, std::uint32_t seed) {
        state.seed = seed;
    }

    void set_origin(Rvg32bState &state, std::span<const std::int32_t> coords) {
        if(coords.size() != state.dimensions)
            throw std::runtime_error("Coordinate size does not match the number of dimensions");

        state.effective_dims = state.dimensions;
        state.wraps = 0;

        for(std::size_t i = 0; i < state.dimensions; i++)
            state.coords[i] = static_cast<std::uint32_t>(coords[i]);
        for(std::size_t i = state.dimensions; i < 16; i++)
            state.coords[i] = 0;
    }

    void set_wrap_policy(Rvg32bState &state, WrapPolicy policy) {
        state.wrap_policy = policy;
    }

    void set_advance_policy(Rvg32bState &state, std::uint32_t policy) {
        if(policy == 0 || policy > state.dimensions)
            throw std::runtime_error("Unsupported advance policy for the current number of dimensions");

        state.advance_policy = policy;
    }

    // 64b state-functions
    void set_dimensions(Rvg64bState &state, std::uint64_t dimensions) {
        if(dimensions == 0 || dimensions > 16)
            throw std::runtime_error("Unsupported number of dimensions");

        if(dimensions < state.dimensions)
            state.advance_policy = 1; // Reset advance policy if reducing dimensions

        state.dimensions = dimensions;
        state.effective_dims = state.dimensions;
    }
    
    void set_seed(Rvg64bState &state, std::uint64_t seed) {
        state.seed = seed;
    }

    void set_origin(Rvg64bState &state, std::span<const std::int64_t> coords) {
        if(coords.size() != state.dimensions)
            throw std::runtime_error("Coordinate size does not match the number of dimensions");

        state.effective_dims = state.dimensions;
        state.wraps = 0;

        for(std::size_t i = 0; i < state.dimensions; i++)
            state.coords[i] = static_cast<std::uint64_t>(coords[i]);
        for(std::size_t i = state.dimensions; i < 16; i++)
            state.coords[i] = 0;
    }

    void set_wrap_policy(Rvg64bState &state, WrapPolicy policy) {
        state.wrap_policy = policy;
    }

    void set_advance_policy(Rvg64bState &state, std::uint64_t policy) {
        if(policy == 0 || policy > state.dimensions)
            throw std::runtime_error("Unsupported advance policy for the current number of dimensions");

        state.advance_policy = policy;
    }


    std::uint32_t next_32b_value(Rvg32bState &state)
    {
        std::uint32_t value = 0;

        // Get the value for the current state
        if(state.dimensions == 1 && state.effective_dims == 1)
            value = rvg::simplehash::get_32b_value_1d(state.seed, state.coords[0]);
        else
            value = rvg::simplehash::get_32b_value_xd_internal(state.seed, state.effective_dims, state.coords);

        // Advance to next coordinate
        state.coords[state.advance_policy - 1]++;

        // Update the state for the next call based on the advance policy and wrap policy
        if (state.coords[state.advance_policy - 1] == 0) {
            state.wraps++;

            switch (state.wrap_policy)
            {
            case WrapPolicy::WrapAround:
                break;
            case WrapPolicy::IncreaseNextDimension:
                for(std::size_t i = state.advance_policy; i < 16; i++) {        // Allow wrap around for all remaining dimensions
                    state.coords[i]++;
                    if (i + 1 > state.effective_dims)
                        state.effective_dims = i + 1;
                    if(state.coords[i] != 0) 
                        break;
                }
                break;
            case WrapPolicy::IncreaseSeed:
                state.seed++;
                break;
            }
        }

        return value;
    }

    std::uint64_t next_64b_value(Rvg64bState &state)
    {
        std::uint64_t value = 0;

        if(state.dimensions == 1 && state.effective_dims == 1)
            value = rvg::simplehash::get_64b_value_1d(state.seed, state.coords[0]);
        else
            value = rvg::simplehash::get_64b_value_xd_internal(state.seed, state.effective_dims, state.coords);

       // Advance to next coordinate
        state.coords[state.advance_policy - 1]++;

        // Update the state for the next call based on the advance policy and wrap policy
        if (state.coords[state.advance_policy - 1] == 0) {
            state.wraps++;

            switch (state.wrap_policy)
            {
            case WrapPolicy::WrapAround:
                break;
            case WrapPolicy::IncreaseNextDimension:
                for(std::size_t i = state.advance_policy; i < 16; i++) {
                    state.coords[i]++;
                    if (i + 1 > state.effective_dims)
                        state.effective_dims = i + 1;
                    if(state.coords[i] != 0)
                        break;
                }
                break;
            case WrapPolicy::IncreaseSeed:
                state.seed++;
                break;
            }
        }

        return value;
    }

    void next_32b_values(Rvg32bState &state, std::uint32_t* output, std::int32_t count) {
        if(count <= 0)
            return;

        std::uint32_t old_coord = state.coords[state.advance_policy - 1];
        std::uint32_t new_coord = state.coords[state.advance_policy - 1] + count;

        // No wrap, get the values directly and return.
        if(new_coord > old_coord) {
            if(state.dimensions == 1 && state.effective_dims == 1)
                rvg::simplehash::get_32b_values_1d(output, state.seed, state.coords[0], static_cast<std::int32_t>(count));
            else
                rvg::simplehash::get_32b_values_xd_internal(output, state.seed, state.effective_dims, state.coords, state.advance_policy - 1, count);

            state.coords[state.advance_policy - 1] = new_coord;
            return;
        }

        // Wrap occurred, handle the first part before the wrap.
        std::uint32_t first_count = -old_coord;
        if(state.dimensions == 1 && state.effective_dims == 1)
            rvg::simplehash::get_32b_values_1d(output, state.seed, state.coords[0], static_cast<std::int32_t>(first_count));
        else
            rvg::simplehash::get_32b_values_xd_internal(output, state.seed, state.effective_dims, state.coords, state.advance_policy - 1, first_count);
        output += first_count;

        // Update the coordinate to reflect the wrap.
        state.coords[state.advance_policy - 1] = 0;
        state.wraps++;

        switch (state.wrap_policy)
        {
        case WrapPolicy::WrapAround:
            break;
        case WrapPolicy::IncreaseNextDimension:
            for(std::size_t i = state.advance_policy; i < 16; i++) {
                state.coords[i]++;
                if (i + 1 > state.effective_dims)
                    state.effective_dims = i + 1;
                if(state.coords[i] != 0)
                    break;
            }
            break;
        case WrapPolicy::IncreaseSeed:
            state.seed++;
            break;
        }        

        // Handle the remaining values after the wrap.
        if(new_coord > 0) {
            if(state.dimensions == 1 && state.effective_dims == 1)
                rvg::simplehash::get_32b_values_1d(output, state.seed, state.coords[0], static_cast<std::int32_t>(new_coord));
            else
                rvg::simplehash::get_32b_values_xd_internal(output, state.seed, state.effective_dims, state.coords, state.advance_policy - 1, new_coord);
            state.coords[state.advance_policy - 1] = new_coord;
        }

    }

    void next_64b_values(Rvg64bState &state, std::uint64_t* output, std::int64_t count) {
        if(count <= 0)
            return;

        std::uint64_t old_coord = state.coords[state.advance_policy - 1];
        std::uint64_t new_coord = state.coords[state.advance_policy - 1] + count;

        // No wrap, get the values directly and return.
        if(new_coord > old_coord) {
            if(state.dimensions == 1 && state.effective_dims == 1)
                rvg::simplehash::get_64b_values_1d(output, state.seed, state.coords[0], static_cast<std::int64_t>(count));
            else
                rvg::simplehash::get_64b_values_xd_internal(output, state.seed, state.effective_dims, state.coords, state.advance_policy - 1, count);

            state.coords[state.advance_policy - 1] = new_coord;
            return;
        }

        // Wrap occurred, handle the first part before the wrap.
        std::uint64_t first_count = -old_coord;
        if(state.dimensions == 1 && state.effective_dims == 1)
            rvg::simplehash::get_64b_values_1d(output, state.seed, state.coords[0], static_cast<std::int64_t>(first_count));
        else
            rvg::simplehash::get_64b_values_xd_internal(output, state.seed, state.effective_dims, state.coords, state.advance_policy - 1, first_count);
        output += first_count;

        // Update the coordinate to reflect the wrap.
        state.coords[state.advance_policy - 1] = 0;
        state.wraps++;

        switch (state.wrap_policy)
        {
        case WrapPolicy::WrapAround:
            break;
        case WrapPolicy::IncreaseNextDimension:
            for(std::size_t i = state.advance_policy; i < 16; i++) {
                state.coords[i]++;
                if (i + 1 > state.effective_dims)
                    state.effective_dims = i + 1;
                if(state.coords[i] != 0)
                    break;
            }
            break;
        case WrapPolicy::IncreaseSeed:
            state.seed++;
            break;
        }        

        // Handle the remaining values after the wrap.
        if(new_coord > 0) {
            if(state.dimensions == 1 && state.effective_dims == 1)
                rvg::simplehash::get_64b_values_1d(output, state.seed, state.coords[0], static_cast<std::int64_t>(new_coord));
            else
                rvg::simplehash::get_64b_values_xd_internal(output, state.seed, state.effective_dims, state.coords, state.advance_policy - 1, new_coord);
            state.coords[state.advance_policy - 1] = new_coord;
        }

    }

    void skip_32b_value(Rvg32bState &state) {
        state.coords[state.advance_policy - 1]++;

        // Update the state for the next call based on the advance policy and wrap policy
        if (state.coords[state.advance_policy - 1] == 0) {
            state.wraps++;

            switch (state.wrap_policy)
            {
            case WrapPolicy::WrapAround:
                break;
            case WrapPolicy::IncreaseNextDimension:
                for(std::size_t i = state.advance_policy; i < 16; i++) {
                    state.coords[i]++;
                    if (i + 1 > state.effective_dims)
                        state.effective_dims = i + 1;
                    if(state.coords[i] != 0)
                        break;
                }
                break;
            case WrapPolicy::IncreaseSeed:
                state.seed++;
                break;
            }
        }
    }

    void skip_64b_value(Rvg64bState &state) {
        state.coords[state.advance_policy - 1]++;

        // Update the state for the next call based on the advance policy and wrap policy
        if (state.coords[state.advance_policy - 1] == 0) {
            state.wraps++;

            switch (state.wrap_policy)
            {
            case WrapPolicy::WrapAround:
                break;
            case WrapPolicy::IncreaseNextDimension:
                for(std::size_t i = state.advance_policy; i < 16; i++) {
                    state.coords[i]++;
                    if (i + 1 > state.effective_dims)
                        state.effective_dims = i + 1;
                    if(state.coords[i] != 0)
                        break;
                }
                break;
            case WrapPolicy::IncreaseSeed:
                state.seed++;
                break;
            }
        }
    }    


    void skip_32b_values(Rvg32bState &state, std::int32_t count) {
        if(count <= 0)
            return;

        std::uint32_t old_coord = state.coords[state.advance_policy - 1];
        state.coords[state.advance_policy - 1] += count;

        // Update the state for the next call based on the advance policy and wrap policy
        if (state.coords[state.advance_policy - 1] < old_coord) {
            state.wraps++;

            switch (state.wrap_policy)
            {
            case WrapPolicy::WrapAround:
                break;
            case WrapPolicy::IncreaseNextDimension:
                for(std::size_t i = state.advance_policy; i < 16; i++) {
                    state.coords[i]++;
                    if (i + 1 > state.effective_dims)
                        state.effective_dims = i + 1;
                    if(state.coords[i] != 0)
                        break;
                }
                break;
            case WrapPolicy::IncreaseSeed:
                state.seed++;
                break;
            }
        }
    }

    void skip_64b_values(Rvg64bState &state, std::int64_t count) {
        if(count <= 0)
            return;

        std::uint64_t old_coord = state.coords[state.advance_policy - 1];
        state.coords[state.advance_policy - 1] += count;

        // Update the state for the next call based on the advance policy and wrap policy
        if (state.coords[state.advance_policy - 1] < old_coord) {
            state.wraps++;

            switch (state.wrap_policy)
            {
            case WrapPolicy::WrapAround:
                break;
            case WrapPolicy::IncreaseNextDimension:
                for(std::size_t i = state.advance_policy; i < 16; i++) {
                    state.coords[i]++;
                    if (i + 1 > state.effective_dims)
                        state.effective_dims = i + 1;
                    if(state.coords[i] != 0)
                        break;
                }
                break;
            case WrapPolicy::IncreaseSeed:
                state.seed++;
                break;
            }
        }
    }    

} // namespace rvg::stateful::simplehash