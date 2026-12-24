#include "cartan/render/renderer.h"

#include <stdexcept>
#include <string>

#include <glad/gl.h>

namespace cartan::render {

void Renderer::initialize(GLLoader loader) {
  const int version = gladLoadGL(loader);

  if (version == 0) {
    throw std::runtime_error("Failed to load OpenGL");
  }

  if (version < GLAD_MAKE_VERSION(4, 1)) {
    throw std::runtime_error("OpenGL 4.1 required, got " +
                             std::to_string(GLAD_VERSION_MAJOR(version)) + "." +
                             std::to_string(GLAD_VERSION_MINOR(version)));
  }
}

void Renderer::release() {}

void Renderer::render(const Target &target) {
  glBindFramebuffer(GL_FRAMEBUFFER, target.framebuffer);
  glViewport(target.x, target.y, target.width, target.height);

  glEnable(GL_SCISSOR_TEST);
  glScissor(target.x, target.y, target.width, target.height);

  glColorMask(GL_TRUE, GL_TRUE, GL_TRUE, GL_TRUE);
  glDepthMask(GL_TRUE);

  glClearColor(0.12f, 0.13f, 0.15f, 1.0f);
  glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

  glDisable(GL_SCISSOR_TEST);
}

} // namespace cartan::render
