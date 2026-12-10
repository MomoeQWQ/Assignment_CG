#pragma once
#include "GEMMath.h"
#include "Core.h"
#include "GEMLoader.h"
#include "Texture.h"
#include <d3d12.h>

struct STATIC_VERTEX
{
	Vec3 pos;
	Vec3 normal;
	Vec4 tangent;
	float tu;
	float tv;
};

struct ANIMATED_VERTEX
{
	Vec3 pos;
	Vec3 normal;
	Vec4 tangent;
	float tu;
	float tv;
	unsigned int bonesIDs[4];
	float boneWeights[4];
};

inline const D3D12_INPUT_LAYOUT_DESC& getStaticLayout() 
{
	static const D3D12_INPUT_ELEMENT_DESC inputLayoutStatic[] = {
	{ "POSITION" , 0, DXGI_FORMAT_R32G32B32_FLOAT , 0, D3D12_APPEND_ALIGNED_ELEMENT ,
	D3D12_INPUT_CLASSIFICATION_PER_VERTEX_DATA , 0 },
	{ "NORMAL" , 0, DXGI_FORMAT_R32G32B32_FLOAT , 0, D3D12_APPEND_ALIGNED_ELEMENT ,
	D3D12_INPUT_CLASSIFICATION_PER_VERTEX_DATA , 0 },
	{ "TANGENT" , 0, DXGI_FORMAT_R32G32B32A32_FLOAT , 0,
	D3D12_APPEND_ALIGNED_ELEMENT , D3D12_INPUT_CLASSIFICATION_PER_VERTEX_DATA , 0 },
	{ "TEXCOORD" , 0, DXGI_FORMAT_R32G32_FLOAT , 0, D3D12_APPEND_ALIGNED_ELEMENT ,
	D3D12_INPUT_CLASSIFICATION_PER_VERTEX_DATA , 0 },
	};
	static const D3D12_INPUT_LAYOUT_DESC desc = { inputLayoutStatic , 4 };
	return desc;
}

inline const D3D12_INPUT_LAYOUT_DESC& getAnimatedLayout() {
	static const D3D12_INPUT_ELEMENT_DESC inputLayoutAnimated[] = {
	{ "POSITION" , 0, DXGI_FORMAT_R32G32B32_FLOAT , 0, D3D12_APPEND_ALIGNED_ELEMENT ,
	D3D12_INPUT_CLASSIFICATION_PER_VERTEX_DATA , 0 },
	{ "NORMAL" , 0, DXGI_FORMAT_R32G32B32_FLOAT , 0, D3D12_APPEND_ALIGNED_ELEMENT ,
	D3D12_INPUT_CLASSIFICATION_PER_VERTEX_DATA , 0 },
	{ "TANGENT" , 0, DXGI_FORMAT_R32G32B32A32_FLOAT , 0, D3D12_APPEND_ALIGNED_ELEMENT ,
	D3D12_INPUT_CLASSIFICATION_PER_VERTEX_DATA , 0 },
	{ "TEXCOORD" , 0, DXGI_FORMAT_R32G32_FLOAT , 0, D3D12_APPEND_ALIGNED_ELEMENT ,
	D3D12_INPUT_CLASSIFICATION_PER_VERTEX_DATA , 0 },
	{ "BONEIDS" , 0, DXGI_FORMAT_R32G32B32A32_UINT , 0, D3D12_APPEND_ALIGNED_ELEMENT ,
	D3D12_INPUT_CLASSIFICATION_PER_VERTEX_DATA , 0 },
	{ "BONEWEIGHTS" , 0, DXGI_FORMAT_R32G32B32A32_FLOAT , 0, D3D12_APPEND_ALIGNED_ELEMENT ,
	D3D12_INPUT_CLASSIFICATION_PER_VERTEX_DATA , 0 },
	};
	static const D3D12_INPUT_LAYOUT_DESC desc = { inputLayoutAnimated , 6 };
	return desc;
}

inline const D3D12_INPUT_LAYOUT_DESC& getInstancedLayout() 
{
	static const D3D12_INPUT_ELEMENT_DESC inputLayoutStatic[] = {
	{ "POSITION" , 0, DXGI_FORMAT_R32G32B32_FLOAT , 0, D3D12_APPEND_ALIGNED_ELEMENT ,
	D3D12_INPUT_CLASSIFICATION_PER_VERTEX_DATA , 0 },
	{ "NORMAL" , 0, DXGI_FORMAT_R32G32B32_FLOAT , 0, D3D12_APPEND_ALIGNED_ELEMENT ,
	D3D12_INPUT_CLASSIFICATION_PER_VERTEX_DATA , 0 },
	{ "TANGENT" , 0, DXGI_FORMAT_R32G32B32A32_FLOAT , 0,
	D3D12_APPEND_ALIGNED_ELEMENT , D3D12_INPUT_CLASSIFICATION_PER_VERTEX_DATA , 0 },
	{ "TEXCOORD" , 0, DXGI_FORMAT_R32G32_FLOAT , 0, D3D12_APPEND_ALIGNED_ELEMENT ,
	D3D12_INPUT_CLASSIFICATION_PER_VERTEX_DATA , 0 },
	{ "WORLD", 0, DXGI_FORMAT_R32G32B32A32_FLOAT, 1, 0, D3D12_INPUT_CLASSIFICATION_PER_INSTANCE_DATA, 1 },
	{ "WORLD" , 1, DXGI_FORMAT_R32G32B32A32_FLOAT , 1, 16, D3D12_INPUT_CLASSIFICATION_PER_INSTANCE_DATA , 1 },
	{ "WORLD" , 2, DXGI_FORMAT_R32G32B32A32_FLOAT , 1, 32, D3D12_INPUT_CLASSIFICATION_PER_INSTANCE_DATA , 1 },
	{ "WORLD" , 3, DXGI_FORMAT_R32G32B32A32_FLOAT , 1, 48, D3D12_INPUT_CLASSIFICATION_PER_INSTANCE_DATA , 1 },
	};
	static const D3D12_INPUT_LAYOUT_DESC desc = { inputLayoutStatic, 8 };
	return desc;
}


inline STATIC_VERTEX addVertex(Vec3 p, Vec3 n, float tu, float tv)
{
	STATIC_VERTEX v;
	v.pos = p;
	v.normal = n;
	v.tangent = Vec4(0, 0, 0, 1.0f); // For now
	v.tu = tu;
	v.tv = tv;
	return v;
}

class Mesh 
{
public:
	ID3D12Resource* vertexBuffer;
	ID3D12Resource* indexBuffer;
	D3D12_VERTEX_BUFFER_VIEW vbView;
	D3D12_INDEX_BUFFER_VIEW ibView;
	D3D12_INPUT_LAYOUT_DESC inputLayoutDesc;
	unsigned int numMeshIndices;

	void init(Core* core, void* vertices, int vertexSizeInBytes, int numVertices,
		unsigned int* indices, int numIndices) 
	{
		HRESULT hr;
		D3D12_HEAP_PROPERTIES heapprops{};
		heapprops.Type = D3D12_HEAP_TYPE_DEFAULT;
		heapprops.CreationNodeMask = 1;
		heapprops.VisibleNodeMask = 1;

		D3D12_RESOURCE_DESC vbDesc = {};
		vbDesc.Width = numVertices * vertexSizeInBytes;
		vbDesc.Height = 1;
		vbDesc.Dimension = D3D12_RESOURCE_DIMENSION_BUFFER;
		vbDesc.DepthOrArraySize = 1;
		vbDesc.MipLevels = 1;
		vbDesc.SampleDesc.Count = 1;
		vbDesc.SampleDesc.Quality = 0;
		vbDesc.Layout = D3D12_TEXTURE_LAYOUT_ROW_MAJOR;

		core -> device -> CreateCommittedResource(&heapprops, D3D12_HEAP_FLAG_NONE, &vbDesc,
			D3D12_RESOURCE_STATE_COMMON, NULL, IID_PPV_ARGS(&vertexBuffer));
		core -> uploadResource(vertexBuffer, vertices, numVertices * vertexSizeInBytes,
			D3D12_RESOURCE_STATE_VERTEX_AND_CONSTANT_BUFFER);

		vbView.BufferLocation = vertexBuffer -> GetGPUVirtualAddress();
		vbView.StrideInBytes = vertexSizeInBytes;
		vbView.SizeInBytes = numVertices * vertexSizeInBytes;

		D3D12_RESOURCE_DESC ibDesc;
		memset(&ibDesc, 0, sizeof(D3D12_RESOURCE_DESC));
		ibDesc.Width = numIndices * sizeof(unsigned int);
		ibDesc.Height = 1;
		ibDesc.Dimension = D3D12_RESOURCE_DIMENSION_BUFFER;
		ibDesc.DepthOrArraySize = 1;
		ibDesc.MipLevels = 1;
		ibDesc.SampleDesc.Count = 1;
		ibDesc.SampleDesc.Quality = 0;
		ibDesc.Layout = D3D12_TEXTURE_LAYOUT_ROW_MAJOR;
		hr = core -> device -> CreateCommittedResource(&heapprops, D3D12_HEAP_FLAG_NONE, &ibDesc,
			D3D12_RESOURCE_STATE_COMMON, NULL, IID_PPV_ARGS(&indexBuffer));
		core -> uploadResource(indexBuffer, indices, numIndices * sizeof(unsigned int),
			D3D12_RESOURCE_STATE_INDEX_BUFFER);

		ibView.BufferLocation = indexBuffer -> GetGPUVirtualAddress();
		ibView.Format = DXGI_FORMAT_R32_UINT;
		ibView.SizeInBytes = numIndices * sizeof(unsigned int);
		numMeshIndices = numIndices;
	}

	void init(Core* core, std::vector <STATIC_VERTEX > vertices, std::vector <unsigned int> indices)
	{
		init(core, &vertices[0], sizeof(STATIC_VERTEX), vertices.size(), &indices[0], indices.size());
		inputLayoutDesc = getStaticLayout();
	}

	void init(Core* core, std::vector <ANIMATED_VERTEX > vertices, std::vector <unsigned int > indices)
	{
		init(core, &vertices[0], sizeof(ANIMATED_VERTEX), vertices.size(), &indices[0], indices.size());
		inputLayoutDesc = getAnimatedLayout();
	}

	void draw(Core& core) const
	{
		core.getCommandList()->IASetPrimitiveTopology(D3D_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
		core.getCommandList()->IASetVertexBuffers(0, 1, &vbView);
		core.getCommandList()->IASetIndexBuffer(&ibView);
		core.getCommandList()->DrawIndexedInstanced(numMeshIndices, 1, 0, 0, 0);
	}

	void drawInstanced(Core& core, const D3D12_VERTEX_BUFFER_VIEW& instanceView, unsigned int count) const 
	{
		D3D12_VERTEX_BUFFER_VIEW views[2] = { vbView, instanceView };
		core.getCommandList()->IASetPrimitiveTopology(D3D_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
		core.getCommandList()->IASetVertexBuffers(0, 2, views);
		core.getCommandList()->IASetIndexBuffer(&ibView);
		core.getCommandList()->DrawIndexedInstanced(numMeshIndices, count, 0, 0, 0);
	}
};

class Plane 
{
public:
	void init(Core* core, Mesh& mesh)
	{
		std::vector <STATIC_VERTEX > vertices;
		vertices.push_back(addVertex(Vec3(-100, 0, -100), Vec3(0, 1, 0), 0, 0));
		vertices.push_back(addVertex(Vec3(100, 0, -100), Vec3(0, 1, 0), 40, 0));
		vertices.push_back(addVertex(Vec3(-100, 0, 100), Vec3(0, 1, 0), 0, 40));
		vertices.push_back(addVertex(Vec3(100, 0, 100), Vec3(0, 1, 0), 40, 40));
		std::vector <unsigned int > indices;
		indices.push_back(2); indices.push_back(1); indices.push_back(0);
		indices.push_back(1); indices.push_back(2); indices.push_back(3);
		mesh.init(core, vertices, indices);
	}
};

class StaticMesh 
{
public:
	std::vector<Mesh*> meshes;
	std::vector<std::string> textureFilenames;

	void load(Core* core, std::string filename, TextureManager* textures)
	{
		GEMLoader::GEMModelLoader loader;
		std::vector <GEMLoader::GEMMesh> gemmeshes;
		loader.load(filename, gemmeshes);
		for (int i = 0; i < gemmeshes.size(); i++) {
			Mesh* mesh = new Mesh();
			std::vector <STATIC_VERTEX > vertices;
			for (int j = 0; j < gemmeshes[i].verticesStatic.size(); j++)
			{
				STATIC_VERTEX v;
				memcpy(&v, &gemmeshes[i].verticesStatic[j], sizeof(STATIC_VERTEX));
				vertices.push_back(v);
			}
			mesh -> init(core, vertices, gemmeshes[i].indices);
			meshes.push_back(mesh);

			std::string str = gemmeshes[i].material.find("albedo").getValue();
			textureFilenames.push_back(str);
			textures->load(core, str);
		}
	}

	void draw(Core& core, TextureManager* textures)
	{
		for (int i = 0; i < meshes.size(); i++)
		{
			textures->bind(core, textureFilenames[i]);
			meshes[i]->draw(core);
		}
	}
	
	void drawInstanced(Core& core, const D3D12_VERTEX_BUFFER_VIEW& instanceView, unsigned int count, TextureManager* textures) 
	{
		for (int i = 0; i < meshes.size(); i++)
		{
			textures->bind(core, textureFilenames[i]);
			meshes[i]->drawInstanced(core, instanceView, count);
		}
	}
};

class GrassQuad 
{
public:
	void init(Core* core, Mesh& mesh)
	{
		std::vector <STATIC_VERTEX > vertices;
		vertices.push_back(addVertex(Vec3(-0.5, 0, 0), Vec3(0, 1, 0), 0, 1));
		vertices.push_back(addVertex(Vec3(0.5, 0, 0), Vec3(0, 1, 0), 1, 1));
		vertices.push_back(addVertex(Vec3(-0.5, 1, 0), Vec3(0, 1, 0), 0, 0 ));
		vertices.push_back(addVertex(Vec3(0.5, 1, 0), Vec3(0, 1, 0), 1, 0));
		vertices.push_back(addVertex(Vec3(0, 0, -0.5), Vec3(0, 1, 0), 0, 1));
		vertices.push_back(addVertex(Vec3(0, 0, 0.5), Vec3(0, 1, 0), 1, 1));
		vertices.push_back(addVertex(Vec3(0, 1, -0.5), Vec3(0, 1, 0), 0, 0));
		vertices.push_back(addVertex(Vec3(0, 1, 0.5), Vec3(0, 1, 0), 1, 0));
		std::vector <unsigned int > indices;
		indices.push_back(2); indices.push_back(1); indices.push_back(0);
		indices.push_back(1); indices.push_back(2); indices.push_back(3);
		indices.push_back(6); indices.push_back(5); indices.push_back(4);
		indices.push_back(5); indices.push_back(6); indices.push_back(7);
		mesh.init(core, vertices, indices);
	}
};