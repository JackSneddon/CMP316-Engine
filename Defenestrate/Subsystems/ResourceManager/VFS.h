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
		virtual std::vector<std::string> GetItemsInSubdir(const std::string& subDir) const = 0;
		virtual std::vector<std::string> GetItemsOfTypeInSubdir(const std::string& subDir, const std::string& extension) const = 0;
		virtual void MountMessage() const = 0;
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
		virtual std::vector<std::string> GetItemsInSubdir(const std::string& subDir) const final;
		virtual std::vector<std::string> GetItemsOfTypeInSubdir(const std::string& subDir, const std::string& extension) const final;
		virtual void MountMessage() const final;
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
		/// <summary>
		/// Set the file system that the VFS will use.
		/// </summary>
		/// <param name="fileSystem">Unique ptr to the FS.</param>
		void Mount(std::unique_ptr<FileSystem> fileSystem);
		
		/// <summary>
		/// Check if a file exists.
		/// </summary>
		/// <param name="path">File path to check.</param>
		/// <returns>True if exists.</returns>
		bool Exists(const std::string& path) const;
		/// <summary>
		/// Reads the raw byte data of a file.
		/// </summary>
		/// <param name="path">File to read.</param>
		/// <returns>Vector of bytes.</returns>
		std::vector<std::byte> ReadFile(const std::string& path) const;
		/// <summary>
		/// Get the names of all files within a subdirectory, recursively.
		/// </summary>
		/// <param name="subDir">Directory to start in.</param>
		/// <returns>Vector of filepaths.</returns>
		std::vector<std::string> GetItemsInSubdir(const std::string& subDir) const;

		/// <summary>
		/// Get the filepaths to every file in a subdirectory with a certain extension, recursively.
		/// </summary>
		/// <param name="subDir">Directory to start in.</param>
		/// <param name="extension">File extension to allow.</param>
		/// <returns>Vector of filepaths.</returns>
		std::vector<std::string> GetItemsOfTypeInSubdir(const std::string& subDir, const std::string& extension) const;
		
	private:
		std::unique_ptr<FileSystem> fs;
	};
}