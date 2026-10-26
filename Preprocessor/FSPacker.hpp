#pragma once
#include <stdint.h>
#include <string>

#define SHARD_FILE_VERSION 0
#define SHARD_COMPRESSION_BIAS 1048576u

namespace Defenestrate
{
	namespace SHARD
	{
		// SHARD - Simple Here And Ready Data

		/// <summary>
		/// id - identify file format
		/// version - version of the file format
		/// folderPath - path to the original folder
		/// numEntries - number of directories / files
		/// </summary>
		struct SHARDHeader
		{
			char id[6] = { "SHARD" };
			char version = 0;
			char folderPath[127];
			uint32_t numEntries;
		};

		/// <summary>
		/// path - path to the file (relative to SHARD dir)
		/// compressed - true if file is compressed
		/// rawSize - size of file before compression
		/// compressedSize - size of file after compression
		/// size - size of the file in bytes
		/// offset - offset pointing to start of binary data
		/// </summary>
		struct SHARDEntry
		{
			char path[255];
			bool compressed = false;
			uint32_t rawSize = 0;
			uint32_t compressedSize = 0;
			uint32_t offset = 0;
		};

		int CreateShard(char* dir, bool useCompression);
	}
}