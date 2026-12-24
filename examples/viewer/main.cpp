#include <exception>
#include <iostream>

#define GLFW_INCLUDE_NONE
#include <GLFW/glfw3.h>

#include "cartan/render/renderer.h"

namespace {

void run(GLFWwindow *window) {
  cartan::render::Renderer renderer;
  renderer.initialize(glfwGetProcAddress);

  while (!glfwWindowShouldClose(window)) {
    cartan::render::Target target;
    glfwGetFramebufferSize(window, &target.width, &target.height);

    renderer.render(target);

    glfwSwapBuffers(window);
    glfwPollEvents();
  }

  renderer.release();
}

} // namespace

int main() {
  glfwSetErrorCallback([](int, const char *message) {
    std::cerr << "GLFW: " << message << '\n';
  });

  if (!glfwInit()) {
    return 1;
  }

  glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
  glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 1);
  glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
  glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GLFW_TRUE);

  GLFWwindow *window = glfwCreateWindow(1280, 720, "cartan", nullptr, nullptr);
  if (!window) {
    glfwTerminate();
    return 1;
  }

  glfwMakeContextCurrent(window);
  glfwSwapInterval(1);

  int status = 0;
  try {
    run(window);
  } catch (const std::exception &error) {
    std::cerr << error.what() << '\n';
    status = 1;
  }

  glfwDestroyWindow(window);
  glfwTerminate();
  return status;
}
