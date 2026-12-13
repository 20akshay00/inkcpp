/* Copyright (c) 2024 Julian Benda
 *
 * This file is part of inkCPP which is released under MIT license.
 * See file LICENSE.txt or go to
 * https://github.com/JBenda/inkcpp for full license details.
 */
/* The fixed block that a story's run-time strings live in: each line's text, choice texts and
 * strings built by the story, instead of a new char[] each (see string_table::create's @todo).
 *
 * First fit: the block is a row of chunks, each a 4-byte header (its size, in 4-byte units, and
 * whether it is in use) and its bytes. allocate takes the first free chunk that is big enough and
 * splits off what it doesn't need; release marks a chunk free and merges free neighbours. Strings
 * are freed out of order (a line at the next line, a string stored in a variable later), so a
 * bump allocator won't do. The block holds tens of strings, so the walks are short.
 */
#pragma once

#include "config.h"

namespace ink::runtime::internal
{
class string_block
{
public:
	string_block();

	/** length bytes, or nullptr when no free chunk is big enough. */
	char* allocate(unsigned int length);
	/** text must come from allocate. */
	void release(const char* text);

	/** Bytes in chunks in use (headers included), now and at most since the block was made. */
	unsigned int bytes_in_use() const { return _units_in_use * 4; }
	unsigned int peak_bytes_in_use() const { return _peak_units_in_use * 4; }
	static constexpr unsigned int capacity() { return UNITS * 4; }

private:
	static_assert(config::limitStringBytes >= 64, "config::limitStringBytes must be at least 64");
	static_assert(config::limitStringBytes / 4 <= 0xFFFF, "config::limitStringBytes must be under 256 KB");
	static constexpr unsigned int UNITS = config::limitStringBytes / 4;

	struct chunk_header {
		unsigned short units; // the chunk's size, header included
		unsigned short used;
	};
	static_assert(sizeof(chunk_header) == 4);

	chunk_header* at(unsigned int unit) { return &_units[unit]; }

	// The block in 4-byte units, typed as headers: a header can sit at any unit, and the strings
	// between them are written through char pointers, which may alias any type.
	chunk_header _units[UNITS];
	unsigned int _units_in_use      = 0;
	unsigned int _peak_units_in_use = 0;
};
} // namespace ink::runtime::internal
