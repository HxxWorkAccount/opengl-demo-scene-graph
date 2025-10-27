# -*- coding: utf-8 -*-
import os
import sys
from CSharpRunner import CSharpRunner
from RunnerBase import RunnerBase
from Builder.CppBuilder import CppBuilder
from Const.ProjectConfig import CppProjectConfig, CppConfigs, CSharpConfigs
from Utils import PathUtils, RunnerUtils

class CppRunner(RunnerBase):
    BUILDER_CLASS = CppBuilder

    @property
    def NeedRun(self) -> bool:
        return self.projectConfig.needRun

    @staticmethod
    def GetConfigByPath(filepath: str) -> CppProjectConfig:
        for config in CppConfigs.values():
            if PathUtils.SameRoot(filepath, config.cmakeDir):
                return config
        raise Exception("Unknown C++ project.")

if __name__ == "__main__":
    RunnerUtils.Launch(CppRunner)
