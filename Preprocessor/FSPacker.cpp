#include "FSPacker.hpp"
#include <filesystem>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>
#include "lz4.h"
#include <assert.h>

using namespace std::filesystem;

namespace Defenestrate
{
	namespace SHARD
	{

		int CreateShard(char* dir, bool useCompression)
		{
			path p(dir);
			if (!p.has_filename()) p = p.parent_path();
			std::string SHARDName = p.filename().string();

			// create new header
			SHARDHeader header = {};
			header.version = (char)SHARD_FILE_VERSION;
			strncpy(header.folderPath, SHARDName.c_str(), 127);

			// create intermediaries
			std::vector<char> dataBuffer;
			std::vector<SHARDEntry> entries;
			
			// add every file in the dir and subdirs to SHARD
			for (const directory_entry& subFile : recursive_directory_iterator(dir))
			{
				if (subFile.is_directory() || subFile.path().extension()==".SHARD") continue; // don't pack shards into other shards

				std::ifstream fileStream(subFile.path(), std::ios::ate | std::ios::binary);
				assert(fileStream);

				// create file entry
				SHARDEntry entry = {};
				std::string rel = relative(subFile.path(), dir).generic_string();
				strncpy(entry.path, rel.c_str(), sizeof(entry.path) - 1);
				entry.rawSize = (unsigned int)fileStream.tellg();
				entry.offset = (unsigned int)dataBuffer.size();
				entry.compressed = (entry.rawSize > SHARD_COMPRESSION_BIAS) && useCompression;
				fileStream.seekg(0);

				// read file into memory
				std::vector<char> fileData;
				fileData.resize(entry.rawSize);
				fileStream.read(fileData.data(), entry.rawSize);

				// compress if requested
				if (entry.compressed)
				{
					std::vector<char> compressedData;
					compressedData.resize(LZ4_COMPRESSBOUND(entry.rawSize));
					
					int compressedSize = LZ4_compress_default(fileData.data(), compressedData.data(), entry.rawSize, compressedData.size());
					if (compressedSize <= 0) return -1; // compression failed

					entry.compressedSize = (uint32_t)compressedSize;
					dataBuffer.insert(dataBuffer.end(), compressedData.data(), compressedData.data() + compressedSize);
				}
				else
				{
					entry.compressedSize = entry.rawSize;
					dataBuffer.insert(dataBuffer.end(), fileData.begin(), fileData.end());
				}

				entries.push_back(entry);
				fileStream.close();
			}
			
			header.numEntries = entries.size();

			// create shard file
			std::string outputPath = "./Resources/" + SHARDName + ".SHARD";
			std::ofstream output(outputPath, std::ios::binary);

			// write header
			output.write(reinterpret_cast<const char*>(&header), sizeof(SHARDHeader));

			// write entries
			for (auto& entry : entries)
			{
				output.write(reinterpret_cast<const char*>(&entry), sizeof(SHARDEntry));
			}

			// write data
			output.write(dataBuffer.data(), sizeof(char) * dataBuffer.size());

			return 0;
		}
	}
}