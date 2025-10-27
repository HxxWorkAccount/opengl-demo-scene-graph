# -*- coding: utf-8 -*-
import os
import sys
import platform
from Utils import PathUtils

if sys.platform.startswith("win"):
    QT_LIB_LOCATION = ""
elif sys.platform.startswith("darwin"):
    QT_LIB_LOCATION = "/Users/hanshi/Qt/6.9.0/macos/lib"
else:
    raise Exception("Unsupported platform")

def DoExtractQtHeader():
    # 遍历 QT_LIB_LOCATION 下子文件，如果文件是目录且以 .framework 结尾，则进入该目录
    # 进入该目录下的 Headers 目录，把所有文件拷贝到 out/QtHeaders/<name> 下（非递归）

    for item in os.listdir(QT_LIB_LOCATION):
        itemPath = os.path.join(QT_LIB_LOCATION, item)
        if not os.path.isdir(itemPath) or not item.endswith(".framework"):
            continue
        itemName = item[:-len(".framework")]
        headersDir = os.path.join(itemPath, "Headers")
        if not os.path.exists(headersDir):
            print(f"Headers dir not found: {headersDir}")
            continue
        outDir = os.path.join("out/QtHeaders", itemName)
        PathUtils.CheckDir(outDir, True)
        for header in os.listdir(headersDir):
            headerPath = os.path.join(headersDir, header)
            if not os.path.isfile(headerPath): continue
            outHeaderPath = os.path.join(outDir, header)
            PathUtils.CheckFile(outHeaderPath, True)
            with open(headerPath, "rb") as f:
                with open(outHeaderPath, "wb") as outF:
                    outF.write(f.read())

if __name__ == "__main__":
    DoExtractQtHeader()
