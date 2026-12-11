//an upload heap with one slot per draw call, and resets every frame
#pragma once
#include <d3d12.h>
#include "Core.h"

class ConstantBuffer
{
public:
	ID3D12Resource* constantBuffer;
	unsigned char* buffer;
	unsigned int cbSizeInBytes;
	static constexpr int maxDraws = 8192;
	int drawIndex = 0;

	void init(Core* core, unsigned int sizeInBytes, int frames) 
	{
		cbSizeInBytes = (sizeInBytes + 255) & ~255;
		HRESULT hr;
		D3D12_HEAP_PROPERTIES heapprops = {};
		heapprops.Type = D3D12_HEAP_TYPE_UPLOAD;
		heapprops.CreationNodeMask = 1;
		heapprops.VisibleNodeMask = 1;
		D3D12_RESOURCE_DESC cbDesc = {};
		cbDesc.Width = cbSizeInBytes * frames * maxDraws;
		cbDesc.Height = 1;
		cbDesc.Dimension = D3D12_RESOURCE_DIMENSION_BUFFER;
		cbDesc.DepthOrArraySize = 1;
		cbDesc.MipLevels = 1;
		cbDesc.SampleDesc.Count = 1;
		cbDesc.SampleDesc.Quality = 0;
		cbDesc.Layout = D3D12_TEXTURE_LAYOUT_ROW_MAJOR;
		hr = core -> device -> CreateCommittedResource(&heapprops, D3D12_HEAP_FLAG_NONE, &cbDesc,
			D3D12_RESOURCE_STATE_GENERIC_READ, NULL, __uuidof(ID3D12Resource), (void**)&constantBuffer);
		hr = constantBuffer -> Map(0, NULL, (void**)&buffer);
	}

	D3D12_GPU_VIRTUAL_ADDRESS update(void* data, unsigned int sizeInBytes, int frame)
	{
		UINT64 offset = (frame * maxDraws + drawIndex) * cbSizeInBytes;
		memcpy(buffer + offset, data, sizeInBytes);
		D3D12_GPU_VIRTUAL_ADDRESS address = constantBuffer->GetGPUVirtualAddress() + offset;
		drawIndex++;
		return address;
	}

	void reset() 
	{
		drawIndex = 0;
	}
};