from conan import ConanFile
from conan.tools.cmake import CMakeToolchain, CMakeDeps, cmake_layout


class ConanPackage(ConanFile):
    name = "redis-simple-clone"
    version = "0.1.0"
    settings = "os", "compiler", "build_type", "arch"
    requires = (
        "asio/1.38.2",
        "spdlog/1.17.0",
        "gtest/1.17.0",
    )
    tool_requires = "cmake/4.1.2"

    options = {
        "build_tests": [True, False],
    }
    default_options = {"build_tests": False}

    def generate(self):
        deps = CMakeDeps(self)
        deps.generate()

        toolchain = CMakeToolchain(self)
        toolchain.generator = "Unix Makefiles"

        toolchain.cache_variables["BUILD_TESTS"] = self.options.build_tests

        if self.settings.build_type == "Debug":
            toolchain.cache_variables["CMAKE_EXPORT_COMPILE_COMMANDS"] = "ON"

        toolchain.generate()

    def layout(self):
        cmake_layout(self)
