#pragma once
#include <memory>
#include <QString>
#include <QFile>
#include "Graphics/Texture.h"
#include "Graphics/Shader.h"
#include "Graphics/Mesh.h"
#include "Game/GameObject.h"
#include "Game/Scene.h"
// #include "stb_image.h"

namespace YAGE::Utils {

using std::shared_ptr;
using std::unique_ptr;

/*====-------------- Load Qrc Resource --------------====*/

QString    loadQrcText(const QString& qrcPath);
QByteArray loadQrcBinary(const QString& qrcPath);

/*====-------------- Load Image --------------====*/

unique_ptr<unsigned char, void (*)(unsigned char*)>
loadImageFromFile(const char* filePath, int& width, int& height, int& channels, int desiredChannels = 0);
unique_ptr<unsigned char, void (*)(unsigned char*)>
loadImageFromQrc(const QString& qrcPath, int& width, int& height, int& channels, int desiredChannels = 0);
// unique_ptr<unsigned char, void (*)(unsigned char*)>
// loadImageFromMemory(const stbi_uc* source, size_t size, int& width, int& height, int& channels, int desiredChannels = 0);
unique_ptr<unsigned char, void (*)(unsigned char*)> loadImageFromMemory(
    const QByteArray& qByteArray,
    int&              width,
    int&              height,
    int&              channels,
    int               desiredChannels = 0
);

unique_ptr<float, void (*)(float*)> loadHDRImageFromFile(
    const char* filePath,
    int&        width,
    int&        height,
    int&        channels,
    int         desiredChannels = 0
);
unique_ptr<float, void (*)(float*)> loadHDRImageFromQrc(
    const QString& qrcPath,
    int&           width,
    int&           height,
    int&           channels,
    int            desiredChannels = 0
);
// unique_ptr<float, void (*)(float*)>
// loadHDRImageFromMemory(const stbi_uc* source, size_t size, int& width, int& height, int& channels, int desiredChannels = 0);
unique_ptr<float, void (*)(float*)> loadHDRImageFromMemory(
    const QByteArray& qByteArray,
    int&              width,
    int&              height,
    int&              channels,
    int               desiredChannels = 0
);

/*====-------------- Load Graphics Resource --------------====*/

shared_ptr<Graphics::Texture2D> loadTextureFromFile(
    const char*                 filePath,
    Graphics::TextureWrapMode   wrapMode        = Graphics::TextureWrapMode::Repeat,
    Graphics::TextureFilterMode minFilter       = Graphics::TextureFilterMode::LinearMipmapLinear,
    Graphics::TextureFilterMode magFilter       = Graphics::TextureFilterMode::Linear,
    int                         desiredChannels = 0
);
shared_ptr<Graphics::Texture2D> loadTextureFromQrc(
    const QString&              qrcPath,
    Graphics::TextureWrapMode   wrapMode        = Graphics::TextureWrapMode::Repeat,
    Graphics::TextureFilterMode minFilter       = Graphics::TextureFilterMode::LinearMipmapLinear,
    Graphics::TextureFilterMode magFilter       = Graphics::TextureFilterMode::Linear,
    int                         desiredChannels = 0
);

shared_ptr<Graphics::TextureCube> loadTextureCubeFromQrc(
    const QString&              dirPath,
    const QString&              nameExt,
    Graphics::TextureWrapMode   wrapMode        = Graphics::TextureWrapMode::ClampToEdge,
    Graphics::TextureFilterMode minFilter       = Graphics::TextureFilterMode::LinearMipmapLinear,
    Graphics::TextureFilterMode magFilter       = Graphics::TextureFilterMode::Linear,
    int                         desiredChannels = 0
);

Game::GameObject* loadModelFromFile(
    Game::Scene&                               scene,
    string                                     path,
    const string&                              name,
    const shared_ptr<Graphics::ShaderProgram>& defaultShaderProgram
);

}  // namespace YAGE::Utils
