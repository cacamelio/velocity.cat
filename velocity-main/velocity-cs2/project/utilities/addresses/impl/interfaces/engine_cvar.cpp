#include <pch/pch.hpp>
#include <utilities/memory/memory.hpp>
#include <utilities/addresses/addresses.hpp>

#include "../../interfaces.hpp"

namespace interfaces {

	c_convar* c_engine_cvar::find(std::uint32_t name_hash)
	{
		constexpr std::uint16_t invalid_index = static_cast<std::uint16_t>(-1);
		constexpr std::uint16_t capacity_mask = 0x7FFF;

		const auto capacity = static_cast<std::uint16_t>(m_allocation_count & capacity_mask);
		if (m_head != invalid_index && (!m_container || capacity == 0))
			return 0;

		auto current = m_head;
		for (std::size_t visited = 0; current != invalid_index && visited < capacity; ++visited)
		{
			if (!m_container || current >= capacity)
				return 0;

			const auto entry = m_container[current];
			if (entry.m_cvar && entry.m_cvar->m_name)
			{
				if (fnv1a::runtime_hash(entry.m_cvar->m_name) == name_hash)
					return entry.m_cvar;
			}

			current = entry.m_next_index;
		}

		return 0;
	}

	bool c_engine_cvar::unlock_all()
	{
		constexpr std::uint64_t FCVAR_DEVELOPMENTONLY = (1ull << 1);
		constexpr std::uint64_t FCVAR_HIDDEN = (1ull << 4);
		constexpr std::uint64_t FCVAR_REGISTRY_RESTRICTED = (1ull << 10);
		constexpr auto restriction_mask = FCVAR_DEVELOPMENTONLY | FCVAR_HIDDEN | FCVAR_REGISTRY_RESTRICTED;

		constexpr std::uint16_t invalid_index = static_cast<std::uint16_t>(-1);
		constexpr std::uint16_t capacity_mask = 0x7FFF;

		const auto capacity = static_cast<std::uint16_t>(m_allocation_count & capacity_mask);
		if (m_head != invalid_index && (!m_container || capacity == 0))
			return false;

		auto current = m_head;
		for (std::size_t visited = 0; current != invalid_index && visited < capacity; ++visited)
		{
			if (!m_container || current >= capacity)
				return false;

			const auto entry = m_container[current];
			if (entry.m_cvar)
				entry.m_cvar->m_flags &= ~restriction_mask;

			current = entry.m_next_index;
		}

		return current == invalid_index;
	}

} // namespace interfaces