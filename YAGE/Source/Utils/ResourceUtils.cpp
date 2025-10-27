#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"
#include <algorithm>
#include <iostream>
#include <memory>
#include <unordered_map>
#include "ResourceUtils.h"
#include <QTextStream>
#include <QDebug>
#include <assimp/Importer.hpp>
#include <assimp/scene.h>
#include <assimp/postprocess.h>

namespace YAGE::Utils {

using namespace std;

/*====-------------- Load Qrc Resource --------------====*/

QString loadQrcText(const QString& qrcPath) {
    QFile file(qrcPath);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        qWarning() << "Could not open resource file: " << qrcPath << file.errorString();
        return QString();  // 返回空字符串或处理错误
    }
    QTextStream in(&file);
    QString     content = in.readAll();  // 读取所有文本内容
    file.close();
    return content;
}

QByteArray loadQrcBinary(const QString& qrcPath) {
    QFile file(qrcPath);
    if (!file.open(QIODevice::ReadOnly)) {
        qWarning() << "Could not open resource file: " << qrcPath << file.errorString();
        return QByteArray();  // 返回空字节数组或处理错误
    }
    QByteArray data = file.readAll();  // 读取所有二进制内容
    file.close();
    return data;
}

/*====-------------- Load Image --------------====*/

static void stbiLDRDeleter(unsigned char* data) {
    if (data) stbi_image_free(data);
}
static void stbiHDRDeleter(float* data) {
    if (data) stbi_image_free(data);
}

unique_ptr<unsigned char, void (*)(unsigned char*)>
loadImageFromFile(const char* filePath, int& width, int& height, int& channels, int desiredChannels) {
    unsigned char* data = stbi_load(filePath, &width, &height, &channels, desiredChannels);
    if (!data) {
        throw runtime_error("Failed to load image: " + string(filePath));
    }
    return unique_ptr<unsigned char, void (*)(unsigned char*)>(data, stbiLDRDeleter);
}
unique_ptr<unsigned char, void (*)(unsigned char*)>
loadImageFromQrc(const QString& qrcPath, int& width, int& height, int& channels, int desiredChannels) {
    QByteArray qByteArray = loadQrcBinary(qrcPath);
    return loadImageFromMemory(qByteArray, width, height, channels, desiredChannels);
}
unique_ptr<unsigned char, void (*)(unsigned char*)> loadImageFromMemory(
    const stbi_uc* source,
    size_t         size,
    int&           width,
    int&           height,
    int&           channels,
    int            desiredChannels
) {
    unsigned char* data = stbi_load_from_memory(
        reinterpret_cast<const stbi_uc*>(source), size, &width, &height, &channels, desiredChannels
    );
    if (!data) {
        throw runtime_error("Failed to load image from memory");
    }
    return unique_ptr<unsigned char, void (*)(unsigned char*)>(data, stbiLDRDeleter);
}
unique_ptr<unsigned char, void (*)(unsigned char*)> loadImageFromMemory(
    const QByteArray& qByteArray,
    int&              width,
    int&              height,
    int&              channels,
    int               desiredChannels
) {
    return loadImageFromMemory(
        reinterpret_cast<const stbi_uc*>(qByteArray.constData()), qByteArray.size(), width, height,
        channels, desiredChannels
    );
}

unique_ptr<float, void (*)(float*)>
loadHDRImageFromFile(const char* filePath, int& width, int& height, int& channels, int desiredChannels) {
    float* data = stbi_loadf(filePath, &width, &height, &channels, desiredChannels);
    if (!data) {
        throw runtime_error("Failed to load image: " + string(filePath));
    }
    return unique_ptr<float, void (*)(float*)>(data, stbiHDRDeleter);
}
unique_ptr<float, void (*)(float*)>
loadHDRImageFromQrc(const QString& qrcPath, int& width, int& height, int& channels, int desiredChannels) {
    QByteArray qByteArray = loadQrcBinary(qrcPath);
    return loadHDRImageFromMemory(qByteArray, width, height, channels, desiredChannels);
}
unique_ptr<float, void (*)(float*)> loadHDRImageFromMemory(
    const stbi_uc* source,
    size_t         size,
    int&           width,
    int&           height,
    int&           channels,
    int            desiredChannels
) {
    float* data = stbi_loadf_from_memory(
        reinterpret_cast<const stbi_uc*>(source), size, &width, &height, &channels, desiredChannels
    );
    if (!data) {
        throw runtime_error("Failed to load image from memory");
    }
    return unique_ptr<float, void (*)(float*)>(data, stbiHDRDeleter);
}
unique_ptr<float, void (*)(float*)> loadHDRImageFromMemory(
    const QByteArray& qByteArray,
    int&              width,
    int&              height,
    int&              channels,
    int               desiredChannels
) {
    return loadHDRImageFromMemory(
        reinterpret_cast<const stbi_uc*>(qByteArray.constData()), qByteArray.size(), width, height,
        channels, desiredChannels
    );
}

/*====-------------- Load Graphics Resource --------------====*/

static shared_ptr<Graphics::Texture2D> loadTexture2DHelper(
    int                         width,
    int                         height,
    int                         channels,
    Graphics::TextureWrapMode   wrapMode,
    Graphics::TextureFilterMode minFilter,
    Graphics::TextureFilterMode magFilter,
    const void*                 data
) {
    GLenum format = channels == 3 ? GL_RGB : GL_RGBA;
    auto   texture =
        make_shared<Graphics::Texture2D>(format, Graphics::Texture2D::TextureData{width, height});
    texture->quickSet(
        wrapMode, wrapMode, wrapMode, minFilter, magFilter, format, GL_UNSIGNED_BYTE, data
    );
    return texture;
}

shared_ptr<Graphics::Texture2D> loadTextureFromFile(
    const char*                 filePath,
    Graphics::TextureWrapMode   wrapMode,
    Graphics::TextureFilterMode minFilter,
    Graphics::TextureFilterMode magFilter,
    int                         desiredChannels
) {
    int  width, height, channels;
    auto data = loadImageFromFile(filePath, width, height, channels, desiredChannels);
    return loadTexture2DHelper(
        width, height, channels, wrapMode, minFilter, magFilter,
        reinterpret_cast<const void*>(data.get())
    );
}

shared_ptr<Graphics::Texture2D> loadTextureFromQrc(
    const QString&              qrcPath,
    Graphics::TextureWrapMode   wrapMode,
    Graphics::TextureFilterMode minFilter,
    Graphics::TextureFilterMode magFilter,
    int                         desiredChannels
) {
    int  width, height, channels;
    auto data = loadImageFromQrc(qrcPath, width, height, channels, desiredChannels);
    return loadTexture2DHelper(
        width, height, channels, wrapMode, minFilter, magFilter,
        reinterpret_cast<const void*>(data.get())
    );
}

shared_ptr<Graphics::TextureCube> loadTextureCubeFromQrc(
    const QString&              dirPath,
    const QString&              nameExt,
    Graphics::TextureWrapMode   wrapMode,
    Graphics::TextureFilterMode minFilter,
    Graphics::TextureFilterMode magFilter,
    int                         desiredChannels
) {
    const vector<QString> faceNames = {"right", "left", "top", "bottom", "front", "back"};
    vector<unique_ptr<unsigned char, void (*)(unsigned char*)>> faceData;
    int width = -1, height = -1, channels = -1;

    stbi_set_flip_vertically_on_load(false);
    for (const auto& faceName: faceNames) {
        QString filepath = dirPath + QString("/") + faceName + nameExt;
        if (!QFile::exists(filepath))
            throw runtime_error("Texture cube face file does not exist: " + filepath.toStdString());

        int faceWidth, faceHeight, faceChannels;
        auto data = loadImageFromQrc(filepath, faceWidth, faceHeight, faceChannels, desiredChannels);

        if (width == -1) {  // First image
            width    = faceWidth;
            height   = faceHeight;
            channels = faceChannels;
        } else if (width != faceWidth || height != faceHeight || channels != faceChannels) {
            throw runtime_error("Texture cube faces have different dimensions or channels.");
        }
        faceData.push_back(std::move(data));
    }
    stbi_set_flip_vertically_on_load(true);

    GLenum format = channels == 3 ? GL_RGB : GL_RGBA;
    auto   texture =
        make_shared<Graphics::TextureCube>(format, Graphics::TextureCubeData{width, height});

    texture->quickSet(
        wrapMode, wrapMode, wrapMode, minFilter, magFilter, format, GL_UNSIGNED_BYTE,
        faceData[0].get(), faceData[1].get(), faceData[2].get(), faceData[3].get(),
        faceData[4].get(), faceData[5].get()
    );

    return texture;
}

/* 加载模型 */

namespace {

class LoadModelHelper
{
    Game::Scene&                        m_gameScene;
    const aiScene*                      m_scene;
    const string&                       m_directory;
    const string&                       m_objectName;
    shared_ptr<Graphics::ShaderProgram> m_defaultShaderProgram;

    unordered_map<string, shared_ptr<Graphics::Texture2D>> m_textureCache;

public:
    LoadModelHelper(
        const string&                              objectName,
        Game::Scene&                               gameScene,
        const aiScene*                             scene,
        const string&                              directory,
        const shared_ptr<Graphics::ShaderProgram>& defaultShaderProgram
    )
        : m_gameScene(gameScene),
          m_scene(scene),
          m_directory(directory),
          m_objectName(objectName),
          m_defaultShaderProgram(defaultShaderProgram) { }

    Game::GameObject* generateGameObject() {
        Game::GameObject* rootObject = m_gameScene.createGameObject(m_objectName);
        processNode(rootObject, m_scene->mRootNode);
        return rootObject;
    }

private:
    void processNode(Game::GameObject* parentObject, aiNode* node) {
        // 创建节点
        Game::GameObject* nodeObject = m_gameScene.createGameObject(node->mName.C_Str());
        nodeObject->transform().parent(parentObject->transform());

        // 设置 Transform。注意，Assimp 的变换是相对于父节点的
        aiVector3D   scaling;
        aiQuaternion rotation;
        aiVector3D   position;
        node->mTransformation.Decompose(scaling, rotation, position);

        // 将 Assimp 的数据类型转换为 GLM 的数据类型
        nodeObject->transform().localPosition(glm::vec3(position.x, position.y, position.z));
        nodeObject->transform()
            .localRotation(glm::quat(rotation.w, rotation.x, rotation.y, rotation.z));
        nodeObject->transform().localScale(glm::vec3(scaling.x, scaling.y, scaling.z));

        // 处理当前节点的所有网格（用 submesh 表示）
        vector<Graphics::Vertex>  vertices{};
        vector<unsigned int>      indices{};
        vector<Graphics::SubMesh> subMeshes;
        for (unsigned int i = 0; i < node->mNumMeshes; i++) {
            aiMesh* mesh = m_scene->mMeshes[node->mMeshes[i]];
            subMeshes.push_back(processSubMesh(vertices, indices, mesh));
        }
        // qDebug() << "Node:" << node->mName.C_Str()
        //          << "has" << node->mNumMeshes << "meshes, total vertices:" << vertices.size()
        //          << ", total indices:" << indices.size() << "\n";
        if (!vertices.empty())
            nodeObject->mesh(make_shared<Graphics::Mesh>(vertices, indices, subMeshes));

        // 递归处理所有子节点
        for (unsigned int i = 0; i < node->mNumChildren; i++) {
            processNode(nodeObject, node->mChildren[i]);
        }
    }

    Graphics::SubMesh
    processSubMesh(vector<Graphics::Vertex>& vertices, vector<unsigned int>& indices, aiMesh* mesh) {
        size_t       vertexOffset = vertices.size();
        unsigned int indexOffset  = indices.size();
        unsigned int indexCount   = 0;

        // qDebug() << "Processing mesh:" << mesh->mName.C_Str()
        //          << "with" << mesh->mNumVertices << "vertices and" << mesh->mNumFaces << "faces";

        // 遍历顶点
        for (unsigned int i = 0; i < mesh->mNumVertices; i++) {
            Graphics::Vertex vertex{};
            // 位置
            vertex.position[0] = mesh->mVertices[i].x;
            vertex.position[1] = mesh->mVertices[i].y;
            vertex.position[2] = mesh->mVertices[i].z;
            // 法线
            if (mesh->HasNormals()) {
                vertex.normal[0] = mesh->mNormals[i].x;
                vertex.normal[1] = mesh->mNormals[i].y;
                vertex.normal[2] = mesh->mNormals[i].z;
            }
            // 纹理坐标 (只取第一个)
            if (mesh->mTextureCoords[0]) {
                vertex.texCoord[0] = mesh->mTextureCoords[0][i].x;
                vertex.texCoord[1] = mesh->mTextureCoords[0][i].y;
            }
            vertices.push_back(vertex);
        }

        // 遍历面，获取索引
        for (unsigned int i = 0; i < mesh->mNumFaces; i++) {
            aiFace face = mesh->mFaces[i];
            for (unsigned int j = 0; j < face.mNumIndices; j++) {
                indices.push_back(face.mIndices[j] + vertexOffset);
                indexCount++;
            }
        }

        // 处理材质
        shared_ptr<Graphics::BlinnPhongMaterial> material =
            make_shared<Graphics::BlinnPhongMaterial>(m_defaultShaderProgram);
        if (mesh->mMaterialIndex >= 0) {
            aiMaterial* aiMat = m_scene->mMaterials[mesh->mMaterialIndex];

            // 加载漫反射贴图 (Albedo)
            auto diffuseMaps = loadMaterialTextures(aiMat, aiTextureType_DIFFUSE);
            if (!diffuseMaps.empty()) {
                material->albedo = diffuseMaps[0];
            }

            // 加载镜面反射贴图 (Specular)
            auto specularMaps = loadMaterialTextures(aiMat, aiTextureType_SPECULAR);
            if (!specularMaps.empty()) {
                material->specular = specularMaps[0];
            }
        }

        return {indexOffset, indexCount, std::move(material)};
    }

    vector<shared_ptr<Graphics::Texture2D>>
    loadMaterialTextures(aiMaterial* mat, aiTextureType type) {
        vector<shared_ptr<Graphics::Texture2D>> textures;
        for (unsigned int i = 0; i < mat->GetTextureCount(type); i++) {
            aiString str;
            mat->GetTexture(type, i, &str);

            // 拼接出完整的贴图文件路径
            string texturePath = m_directory + '/' + str.C_Str();
            if (m_textureCache.find(texturePath) !=
                m_textureCache.end()) {  // 如果已经加载过，直接使用缓存
                textures.push_back(m_textureCache[texturePath]);
                continue;
            }
            try {
                auto texture                = loadTextureFromFile(texturePath.c_str());
                m_textureCache[texturePath] = texture;  // 缓存加载的纹理
                textures.push_back(texture);
                // qDebug() << "Loaded texture from file:" << texturePath;
            } catch (const std::exception& e) {
                qWarning() << "Failed to load texture from file:" << texturePath.c_str() << e.what();
            }
        }
        return textures;
    }
};

}  // namespace

Game::GameObject* loadModelFromFile(
    Game::Scene&                               scene,
    string                                     path,
    const string&                              name,
    const shared_ptr<Graphics::ShaderProgram>& defaultShaderProgram
) {
    // 规范化路径格式，把 '\\' 转为 '/'
    std::replace(path.begin(), path.end(), '\\', '/');

    // 加载模型
    Assimp::Importer importer;
    const aiScene*   assimpScene = importer.ReadFile(
        path,
        aiProcess_Triangulate | aiProcess_FlipUVs | aiProcess_GenNormals |
            aiProcess_JoinIdenticalVertices | aiProcess_CalcTangentSpace
    );

    // 是否加载成功
    if (!assimpScene || assimpScene->mFlags & AI_SCENE_FLAGS_INCOMPLETE || !assimpScene->mRootNode) {
        qWarning() << "Assimp error:" << importer.GetErrorString();
        return nullptr;
    }
    string directory = path.substr(0, path.find_last_of('/'));  // 模型文件所在的目录
    if (directory == path)                                      // 如果没有找到'/'，说明在当前目录
        directory = ".";

    // 导入场景
    LoadModelHelper helper(name, scene, assimpScene, directory, defaultShaderProgram);
    return helper.generateGameObject();
}

}  // namespace YAGE::Utils
