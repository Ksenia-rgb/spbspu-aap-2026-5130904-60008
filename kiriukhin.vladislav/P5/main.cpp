#include <cstddef>
#include <exception>
#include <iostream>
#include <demo.hpp>
#include <shape-operations.hpp>

namespace {
  void printInfo(kiriukhin::Shape * const * shapes, const std::size_t count)
  {
    double total = 0;
    kiriukhin::rectangle_t frame = shapes[0]->getFrameRect();
    for (std::size_t i = 0; i < count; ++i) {
      total += shapes[i]->getArea();
      if (i != 0) {
        frame = kiriukhin::mergeFrames(frame, shapes[i]->getFrameRect());
      }
      kiriukhin::printShape(*shapes[i], i + 1);
    }
    kiriukhin::printTotal(total, frame);
  }
}

int main()
{
  try {
    kiriukhin::DemoShapes sample;
    kiriukhin::Shape * const shapes[] = {&sample.rectangle, &sample.circle, &sample.bubble};
    const std::size_t count = sizeof(shapes) / sizeof(shapes[0]);
    printInfo(shapes, count);
    const kiriukhin::ScaleInput input = kiriukhin::readScale();
    for (kiriukhin::Shape * const shape : shapes) {
      kiriukhin::scaleAbout(*shape, input.center, input.factor);
    }
    printInfo(shapes, count);
  } catch (const std::exception & e) {
    std::cerr << "Error: " << e.what() << '\n';
    return 1;
  }
  return 0;
}
