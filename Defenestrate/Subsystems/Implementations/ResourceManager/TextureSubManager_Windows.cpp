#include "TextureSubManager_Windows.h"
#include <SDL3_image/SDL_image.h>

namespace Defenestrate
{
	TextureSubManager_Windows::TextureSubManager_Windows()
	{
	}
	ResourceHandle TextureSubManager_Windows::Load(const std::string& name, const std::string& filepath)
	{
		ResourceHandle handle = MakeHandle(name);
		if (registry.contains(handle)) return handle;

		handleNames[handle] = name;

		// load image
		auto rawImageData = vfs->ReadFile(filepath);

		SDL_IOStream* io = SDL_IOFromConstMem(rawImageData.data(), rawImageData.size()); // have to create an iostream to load image from memory
		SDL_Surface* loaded = IMG_Load_IO(io, true);
		if (!loaded)
		{
			DFS_ERROR("Error loading image: %s", SDL_GetError());
			DFS_ASSERT(loaded, "Failed to load texture, is the filepath correct?");
		}

		// convert image to desired format
		SDL_Surface* surface = nullptr;
		surface = SDL_ConvertSurface(loaded, SDL_PIXELFORMAT_RGBA32);
		SDL_DestroySurface(loaded);
		DFS_ASSERT(surface, "Failed to convert texture.");

		// create texture from iamge
		TextureDescription desc;
		desc.dimensions = { surface->w, surface->h };
		desc.rawTexture = (void*)surface;
		desc.pitch = surface->pitch;
		desc.format = DataFormat::R8G8B8A8_UNORM;

		
		// instead of using the static creation for a texture, construct the underlying texture
		// this is the windows implementation of this class, so this is fine.
		registry[handle] = dense.emplace(desc);
		DFS_INFO("Loaded texture '%s' from '%s' with handle '%i'", name.c_str(), filepath.c_str(), handle);
		return handle;
	}

	void* TextureSubManager_Windows::Get(ResourceHandle handle)
	{
		auto it = registry.find(handle);
		if (it == registry.end())
		{
			DFS_ERROR("Requested texture could not be found from the handle (%i) provided! Did you provide the wrong one?", handle);
			return nullptr;
		}

		//TODO: change resource manager to return shared ptrs
		return it->second;
	}

	void TextureSubManager_Windows::Init(std::shared_ptr<VirtualFileSystem> _vfs)
	{
		DFS_INFO("Initialising texture manager...");
		dense = Pool<Texture_DX12>(128);
		vfs = _vfs;
		Load("default", "Textures/DONOTEDELETE.png");
		DFS_INFO("Success!");
	}

	void TextureSubManager_Windows::ShutDown()
	{
		DFS_INFO("Shutting down texture manager...");
		registry.clear();
		DFS_INFO("Success!");
	}

	DataFormat TextureSubManager_Windows::SDLFormatToDFS(uint32_t sdl)
	{
        switch (sdl) {
        case SDL_PIXELFORMAT_RGBA8888:
            return DataFormat::R8G8B8A8_UNORM; // 32-bit RGBA
        case SDL_PIXELFORMAT_ARGB8888:
            return DataFormat::B8G8R8A8_UNORM; // 32-bit BGRA
        case SDL_PIXELFORMAT_RGBX8888:
            return DataFormat::R8G8B8A8_UNORM; // Alpha ignored
        case SDL_PIXELFORMAT_BGRX8888:
            return DataFormat::B8G8R8X8_UNORM; // Alpha ignored
        case SDL_PIXELFORMAT_RGB565:
            return DataFormat::B5G6R5_UNORM;
        case SDL_PIXELFORMAT_BGR565:
            return DataFormat::B5G6R5_UNORM; // Same bit layout
        case SDL_PIXELFORMAT_RGBA4444:
            return DataFormat::B4G4R4A4_UNORM;
        case SDL_PIXELFORMAT_ABGR4444:
            return DataFormat::B4G4R4A4_UNORM; // Needs swizzle
        case SDL_PIXELFORMAT_INDEX8:
            // No direct DXGI format; requires palette expansion
            return DataFormat::UNKNOWN;
        default:
            return DataFormat::UNKNOWN; // Unsupported or needs conversion
        }
	}
}