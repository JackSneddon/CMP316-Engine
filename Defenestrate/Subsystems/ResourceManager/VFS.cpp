#include "VFS.h"
#include <Preprocessor/lz4.h>
#include <filesystem>
#include <fstream>
#include <iostream>

namespace Defenestrate
{
	void VirtualFileSystem::Mount(std::unique_ptr<FileSystem> fileSystem)
	{
		DFS_ASSERT_MSG(fileSystem, "Cannot mount a null file system!");
		fs = std::move(fileSystem);
		fs->MountMessage();
	}

	bool VirtualFileSystem::Exists(const std::string& path) const
	{
		return fs->Exists(path);
	}

	std::vector<std::byte> VirtualFileSystem::ReadFile(const std::string& path) const
	{
		return fs->ReadFile(path);
	}

	std::vector<std::string> VirtualFileSystem::GetItemsInSubdir(const std::string& subDir) const
	{
		return fs->GetItemsInSubdir(subDir);
	}

	std::vector<std::string> VirtualFileSystem::GetItemsOfTypeInSubdir(const std::string& subDir, const std::string& extension) const
	{
		return fs->GetItemsOfTypeInSubdir(subDir, extension);
	}




	SHARDFileSystem::SHARDFileSystem(const std::string& SHARDPath)
	{
		header = {};

		std::ifstream fstream(SHARDPath, std::ios::binary);
		DFS_ASSERT_MSG(fstream, "Failed to open SHARD file provided!");
		shardPath = SHARDPath;

		// read in the header
		fstream.seekg(0);
		fstream.read(reinterpret_cast<char*>(&header), sizeof(SHARD::SHARDHeader));

		// confirm this file is correct
		if (header.version != SHARD_FILE_VERSION) DFS_WARN("Loading a SHARD file with a different version to the current implementation. Current: %c | Provided: %c", SHARD_FILE_VERSION, header.version);

		// read in all entries
		entries.resize(header.numEntries);
		fstream.seekg(sizeof(SHARD::SHARDHeader));
		fstream.read(reinterpret_cast<char*>(entries.data()), header.numEntries * sizeof(SHARD::SHARDEntry));

		fstream.close();
	}

	SHARDFileSystem::~SHARDFileSystem()
	{
	}

	bool SHARDFileSystem::Exists(const std::string& path) const
	{
		bool exists = false;
		auto it = entries.begin();
		while (!exists && it != entries.end())
		{
			exists = it->path == path;
			it++;
		}

		return exists;
	}

	std::vector<std::byte> SHARDFileSystem::ReadFile(const std::string& path) const
	{
		// get entry for this file
		auto it = entries.begin();
		while (it != entries.end())
		{
			if (it->path == path) break;
			it++;
		}
		if (it == entries.end())
		{
			DFS_ERROR("File not found. Requested: %s from SHARD: %s", path.c_str(), header.folderPath);
			return {};
		}
		const SHARD::SHARDEntry& entry = *it;
		
		std::vector<std::byte> data;


		// read in the file
		std::ifstream fstream(shardPath, std::ios::binary);
		const std::streamoff dataStart = sizeof(SHARD::SHARDHeader) + header.numEntries * sizeof(SHARD::SHARDEntry);
		if (entry.compressed)
		{
			// prepare intermediate buffer
			std::vector<char> compressedData;
			compressedData.resize(entry.compressedSize);

			// read in compressed data
			fstream.seekg(dataStart + entry.offset);
			fstream.read(compressedData.data(), entry.compressedSize);

			// decompress into data buffer
			data.resize(entry.rawSize);
			LZ4_decompress_fast(compressedData.data(), reinterpret_cast<char*>(data.data()), entry.rawSize);
		}
		else 
		{
			// read data directly from file into data buffer
			data.resize(entry.rawSize);

			fstream.seekg(dataStart + entry.offset);
			fstream.read(reinterpret_cast<char*>(data.data()), entry.compressedSize);
		}

		fstream.close();

		return data;
	}
	std::vector<std::string> SHARDFileSystem::GetItemsInSubdir(const std::string& subDir) const
	{
		std::vector<std::string> entriesStr;

		for (auto& entry : entries)
		{
			std::string e = entry.path;
			if (e.starts_with(subDir))
			{
				entriesStr.push_back(e);
			}
		}

		return entriesStr;
	}

	std::vector<std::string> SHARDFileSystem::GetItemsOfTypeInSubdir(const std::string& subDir, const std::string& extension) const
	{
		std::vector<std::string> entriesStr;

		for (auto& entry : entries)
		{
			std::string e = entry.path;
			if (e.starts_with(subDir) && e.ends_with(extension))
			{
				entriesStr.push_back(e);
			}
		}

		return entriesStr;
	}

	void SHARDFileSystem::MountMessage() const
	{
		DFS_INFO("SHARD Virtual File System '%s' mounted with %i entries ", header.folderPath, header.numEntries);
	}
}