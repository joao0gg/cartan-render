#pragma once

#include "cartan/render/target.h"

namespace cartan::render {

using GLProc = void (*)();
using GLLoader = GLProc (*)(const char *name);

class Renderer {
public:
  Renderer() = default;

  Renderer(const Renderer &) = delete;
  Renderer &operator=(const Renderer &) = delete;

  void initialize(GLLoader loader);
  void release();

  void render(const Target &target);
};

} // namespace cartan::render
