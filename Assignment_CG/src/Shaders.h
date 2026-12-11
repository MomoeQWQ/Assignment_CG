//reads and compiles vertex/pixel shader from .txt files
#pragma once

#include <d3dcompiler.h>
#include <d3d12.h>
#include <fstream>
#include <sstream>
#include <string>

inline std::string readShader(const std::string& filename)
{
	std::ifstream file(filename);
	std::stringstream buffer;
	buffer << file.rdbuf();
	return buffer.str();
}

class Shader 
{
public:
	//Shaders
	ID3DBlob* vertexShader{};
	ID3DBlob* pixelShader{};

	void load(std::string vertexShaderFile, std::string pixelShaderFile)
	{
		ID3DBlob* status;
		std::string vertexShaderStr = readShader(vertexShaderFile);
		std::string pixelShaderStr = readShader(pixelShaderFile);

		HRESULT hr = D3DCompile(vertexShaderStr.c_str(), strlen(vertexShaderStr.c_str()), NULL,
			NULL, NULL, "VS", "vs_5_0", 0, 0, &vertexShader, &status);
		if (FAILED(hr))
		{
			OutputDebugStringA((char*)status->GetBufferPointer());
		}

		hr = D3DCompile(pixelShaderStr.c_str(), strlen(pixelShaderStr.c_str()), NULL, NULL,
			NULL, "PS", "ps_5_0", 0, 0, &pixelShader, &status);
		if (FAILED(hr))
		{
			OutputDebugStringA((char*)status->GetBufferPointer());
		}
	}
};