#pragma once

namespace cartan::render {

struct Target {
  unsigned int framebuffer = 0;
  int x = 0;
  int y = 0;
  int width = 0;
  int height = 0;
};

} // namespace cartan::render
