#pragma once
#include "Defenestrate/common.h"
#include <Preprocessor/FSPacker.hpp>

namespace Defenestrate
{
	class FileSystem
	{
	public:
		virtual ~FileSystem() = default;
	public:
		virtual bool Exists(const std::string& path) const = 0;
		virtual std::vector<std::byte> ReadFile(const std::string& path) const = 0;
	};

	class SHARDFileSystem final : public FileSystem
	{
	public:
		SHARDFileSystem() = default;
		SHARDFileSystem(const std::string& SHARDPath);
		virtual ~SHARDFileSystem();

	public:
		virtual bool Exists(const std::string& path) const final;
		virtual std::vector<std::byte> ReadFile(const std::string& path) const final;

	private:
		std::string shardPath;
		SHARD::SHARDHeader header;
		std::vector<SHARD::SHARDEntry> entries;
	};

	class VirtualFileSystem final
	{
	public:
		VirtualFileSystem() = default;
		~VirtualFileSystem() = default;
	public:
		void Mount(std::unique_ptr<FileSystem> fileSystem);
		
		bool Exists(const std::string& path) const;
		std::vector<std::byte> ReadFile(const std::string& path) const;
		
	private:
		std::unique_ptr<FileSystem> fs;
	};
}