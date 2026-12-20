#include <pch/pch.hpp>
#include "../security.hpp"

namespace security::prologues {

	namespace detail {

		std::vector<hook_info> hooks{};

	} // namespace detail

	void add( std::uintptr_t target, const std::uint8_t* bytes, std::size_t length )
	{
		if ( !target || !bytes || !length )
		{
			return;
		}

		detail::hooks.push_back( { target, bytes, length } );
		regions::add( target, length );
	}

	hook_info* get( std::uintptr_t address )
	{
		for ( auto& hook : detail::hooks )
		{
			if ( address >= hook.target && address < hook.target + hook.length )
			{
				return &hook;
			}
		}

		return nullptr;
	}

	bool copy_original( std::uintptr_t address, std::size_t size, std::uint8_t* out )
	{
		if ( !address || !size || !out )
		{
			return false;
		}

		bool copied{ false };
		const auto end = address + size;

		for ( const auto& hook : detail::hooks )
		{
			const auto hook_end = hook.target + hook.length;
			if ( address >= hook_end || end <= hook.target )
			{
				continue;
			}

			const auto copy_start = std::max( address, hook.target );
			const auto copy_end = std::min( end, hook_end );
			const auto length = copy_end - copy_start;

			std::memcpy( out + ( copy_start - address ), hook.bytes + ( copy_start - hook.target ), length );
			copied = true;
		}

		return copied;
	}

} // namespace security::prologues