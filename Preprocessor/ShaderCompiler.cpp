#include <d3d12.h>
#include <dxgi1_6.h>
#include <dxcapi.h>
#include <locale>
#include <codecvt>
#include <string>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>
#include <assert.h>
#include <iostream>

using namespace std::filesystem;
namespace Defenestrate
{
	namespace PreProcessor
	{
		void CompileShaders(const std::string& shadersDir, const std::string& entrypoint, const std::string& languageTarget)
		{
            std::wstring_convert<std::codecvt_utf8_utf16<wchar_t>> converter;
            std::wstring wEntry = converter.from_bytes(entrypoint);
            //std::wstring wLangTarget = converter.from_bytes(languageTarget);

			for (const directory_entry& file : directory_iterator(shadersDir))
			{
                if (file.is_directory() || file.path().extension() == ".h" || file.path().extension() == ".cso") continue;

                // compile shader

                IDxcUtils* utils;
                IDxcCompiler3* compiler;
                HRESULT hr;
                DxcCreateInstance(CLSID_DxcUtils, IID_PPV_ARGS(&utils));
                DxcCreateInstance(CLSID_DxcCompiler, IID_PPV_ARGS(&compiler));

                path shaderPath(file);
                std::wstring includeDir = shaderPath.parent_path().wstring();

                // figure out the correct target based on file name
                std::wstring wLangTarget = converter.from_bytes(shaderPath.filename().string().substr(0, 2)+languageTarget);

                IDxcIncludeHandler* includes;
                utils->CreateDefaultIncludeHandler(&includes);

                IDxcBlobEncoding* source;
                hr = utils->LoadFile(shaderPath.c_str(), nullptr, &source);
                assert(SUCCEEDED(hr));

                DxcBuffer buf = { source->GetBufferPointer(), source->GetBufferSize(), DXC_CP_ACP };

                LPCWSTR args[] = { L"-E", wEntry.c_str(), L"-T", wLangTarget.c_str(), L"-I", includeDir.c_str() };

                IDxcResult* result;
                compiler->Compile(&buf, args, _countof(args), includes, IID_PPV_ARGS(&result));

                IDxcBlobUtf8* errors;
                result->GetOutput(DXC_OUT_ERRORS, IID_PPV_ARGS(&errors), nullptr);
                if (errors && errors->GetStringLength() > 0)
                {
                    std::cout << "Error compiling shader: " << errors->GetStringPointer() << "\n";
                }

                result->GetStatus(&hr);
                assert(SUCCEEDED(hr));

                IDxcBlob* object;
                result->GetOutput(DXC_OUT_OBJECT, IID_PPV_ARGS(&object), nullptr);

                utils->Release();
                compiler->Release();
                includes->Release();
                source->Release();
                result->Release();
                errors->Release();

                // write shader to file
                auto outputPath = shaderPath.replace_extension(".cso");
                std::ofstream out(outputPath, std::ios::binary | std::ios::trunc);
                assert(out);
                //std::fprintf(stdout, "Compiling shader. Path: %s | Entry: %s | Target: %s", outputPath.c_str(), entrypoint.c_str(), (shaderPath.filename().string().substr(0, 2) + languageTarget).c_str());
                out.write(static_cast<const char*>(object->GetBufferPointer()), object->GetBufferSize());
                out.close();

                // delete old file so its not added to shard twice, using explicit name because of conflict
                std::filesystem::remove(file);
			}
		}
	}
}