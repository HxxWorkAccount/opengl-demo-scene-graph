# Readme



## Introduction

初次学习 OpenGL 时写的一个练习项目，包含：
- 天空盒、GPU 实例、多光源、模型加载、阴影贴图、Bloom 等效果的实践
- 对 OpenGL 的 OOP 封装（GameObject、Component、Mesh、Shader、Texture、Material...）
- 组件系统：相机、Transform、移动控制、光源…均通过组件的形式挂载在 GameObject 上运行
- 场景图
- 通过简单的序列化在 Qt 前端查看场景图和选中物体的 Transform 属性
- 一堆 Bug ...(*￣０￣)ノ

#### Installation

先按以下指令编译 assimp：
```
cd 3rd/assimp
cmake .
make
```

然后在项目**根目录**执行以下命令即可启动项目：
```
python -u Tools/RunPy.py Tools/Runner/CppRunner.py "e:\Documents\Repositories\opengl-demo-scene-graph\YAGE\Source\Main.cpp"
```

#### 效果图

天空盒与 GPU 实例：
![](.Images/GPUInstanceAndSkybox.png)

模型加载，含漫反射和高光贴图：
![](.Images/Models.png)

透明渲染：
![](.Images/Glass.png)

Bloom 效果：
![](.Images/Bloom.png)














<br>
<br>
<br>
<br>
<br>
<br>

---End---
