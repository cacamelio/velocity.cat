#pragma once

#include <cstddef>
#include <cstdint>
#include <limits>

namespace features::esp::detail {

	inline constexpr std::size_t k_primitive_size{ 0x70 };
	inline constexpr std::size_t k_primitive_material_offset{ 0x20 };
	inline constexpr std::size_t k_primitive_material_copy_offset{ 0x28 };
	inline constexpr std::size_t k_primitive_color_offset{ 0x50 };
	inline constexpr std::size_t k_primitive_draw_order_offset{ 0x58 };
	inline constexpr std::size_t k_primitive_flags_offset{ 0x62 };
	inline constexpr std::uint16_t k_primitive_draw_last{ 0x8 };

	struct primitive_output_buffer
	{
		std::uintptr_t fixed_data{};
		std::int32_t fixed_capacity{};
		std::int32_t fixed_count{};
		std::int32_t overflow_count{};
		std::uint32_t reserved_14{};
		std::uintptr_t overflow_data{};
		std::int32_t overflow_capacity{};
		std::uint32_t overflow_allocation_flags{};

		[[nodiscard]] int count( ) const noexcept
		{
			if ( this->fixed_count < 0 || this->overflow_count < 0 || this->fixed_capacity < 0 || this->overflow_capacity < 0 )
			{
				return -1;
			}

			if ( this->fixed_count > this->fixed_capacity || this->overflow_count > this->overflow_capacity )
			{
				return -1;
			}

			if ( ( this->fixed_count > 0 && !this->fixed_data ) || ( this->overflow_count > 0 && !this->overflow_data ) )
			{
				return -1;
			}

			constexpr auto sane_limit{ 1 << 20 };
			if ( this->fixed_count > sane_limit - this->overflow_count )
			{
				return -1;
			}

			return this->fixed_count + this->overflow_count;
		}

		[[nodiscard]] std::uintptr_t at( int index ) const noexcept
		{
			const auto total = this->count( );
			if ( index < 0 || total < 0 || index >= total )
			{
				return 0;
			}

			if ( index < this->fixed_count )
			{
				return this->fixed_data + static_cast< std::size_t >( index ) * k_primitive_size;
			}

			return this->overflow_data + static_cast< std::size_t >( index - this->fixed_count ) * k_primitive_size;
		}
	};

	[[nodiscard]] inline primitive_output_buffer read_primitive_buffer( std::uintptr_t address )
	{
		if ( !address )
		{
			return {};
		}

		return memory::read< primitive_output_buffer >( address );
	}

	inline void replace_primitive( std::uintptr_t primitive, std::uintptr_t material, const xdraw::color& color )
	{
		if ( !primitive || !material )
		{
			return;
		}

		memory::write< std::uintptr_t >( primitive + k_primitive_material_offset, material );
		memory::write< std::uintptr_t >( primitive + k_primitive_material_copy_offset, material );
		memory::write( primitive + k_primitive_color_offset, color );
	}

	inline void mark_primitive_last( std::uintptr_t primitive )
	{
		if ( !primitive )
		{
			return;
		}

		const auto flags = memory::read< std::uint16_t >( primitive + k_primitive_flags_offset );
		memory::write< std::uint16_t >( primitive + k_primitive_flags_offset, static_cast< std::uint16_t >( flags | k_primitive_draw_last ) );

		const auto order = memory::read< std::int32_t >( primitive + k_primitive_draw_order_offset );
		if ( order < std::numeric_limits< std::int32_t >::max( ) )
		{
			memory::write< std::int32_t >( primitive + k_primitive_draw_order_offset, order + 1 );
		}
	}

} // namespace features::esp::detail
