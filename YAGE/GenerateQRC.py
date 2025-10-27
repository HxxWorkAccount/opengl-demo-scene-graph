# -*- coding: utf-8 -*-
import os

ASSETS_DIRS = [
    "Assets/Audio",
    "Assets/Fonts",
    "Assets/Images",
    "Assets/Videos",
    "Assets/Shader",
]

QRC_PREFIX = "/Assets"
QRC_PATH = "Assets/Assets.qrc"
EXTS = (
    ".glsl", ".png", ".jpg", ".mp3", ".mp4"
    # model
    ".obj", ".mtl", ".fbx"
)

def GenerateQRC():
    resources = []
    for dir in ASSETS_DIRS:
        for root, _, files in os.walk(dir):
            for filenamex in files:
                filepath = os.path.join(root, filenamex)
                if not filenamex.lower().endswith(EXTS): continue
                relpath = os.path.relpath(filepath, "Assets")
                resources.append(relpath.replace("\\", "/"))

    with open(QRC_PATH, "w", encoding="utf-8") as file:
        file.write('<RCC>\n  <qresource prefix="{}">\n'.format(QRC_PREFIX))
        for resource in resources:
            file.write('    <file>{}</file>\n'.format(resource))
            # print(f"Added resource: {resource}")
        file.write('  </qresource>\n</RCC>\n')

if __name__ == "__main__":
    GenerateQRC()
