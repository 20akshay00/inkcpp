/* Copyright (c) 2024 Julian Benda
 *
 * This file is part of inkCPP which is released under MIT license.
 * See file LICENSE.txt or go to
 * https://github.com/JBenda/inkcpp for full license details.
 */
#include "string_block.h"
#include "system.h"

namespace ink::runtime::internal
{
string_block::string_block()
{
	// One free chunk spanning the block.
	*at(0) = chunk_header{static_cast<unsigned short>(UNITS), 0};
}

char* string_block::allocate(unsigned int length)
{
	const unsigned int needed = 1 + (length + 3) / 4; // the header, then the bytes rounded up
	for (unsigned int unit = 0; unit < UNITS; unit += at(unit)->units) {
		chunk_header* chunk = at(unit);
		if (chunk->used || chunk->units < needed)
			continue;
		// Split off the rest when it can hold a header and at least 4 bytes.
		if (chunk->units - needed >= 2) {
			*at(unit + needed) = chunk_header{static_cast<unsigned short>(chunk->units - needed), 0};
			chunk->units       = static_cast<unsigned short>(needed);
		}
		chunk->used = 1;
		_units_in_use += chunk->units;
		if (_units_in_use > _peak_units_in_use)
			_peak_units_in_use = _units_in_use;
		return reinterpret_cast<char*>(chunk + 1);
	}
	return nullptr;
}

void string_block::release(const char* text)
{
	chunk_header* chunk = reinterpret_cast<chunk_header*>(const_cast<char*>(text)) - 1;
	inkAssert(chunk->used, "string_block: releasing a string that isn't in use");
	chunk->used = 0;
	_units_in_use -= chunk->units;
	// Merge every run of free neighbours, so a later long string finds room.
	for (unsigned int unit = 0; unit < UNITS; unit += at(unit)->units) {
		chunk_header* here = at(unit);
		while (! here->used && unit + here->units < UNITS && ! at(unit + here->units)->used) {
			here->units = static_cast<unsigned short>(here->units + at(unit + here->units)->units);
		}
	}
}
} // namespace ink::runtime::internal
