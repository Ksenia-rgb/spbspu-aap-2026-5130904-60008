#include <cstddef>
#include <exception>
#include <iostream>
#include <demo.hpp>
#include <shape-operations.hpp>

#include "composite-shape.hpp"

namespace kiriukhin {
  kiriukhin::CompositeShape makeShapes()
  {
    const kiriukhin::DemoShapes sample;
    kiriukhin::CompositeShape shapes;
    shapes.append(sample.rectangle);
    shapes.append(sample.circle);
    shapes.append(sample.bubble);
    return shapes;
  }

  void printInfo(const kiriukhin::CompositeShape & shapes)
  {
    for (std::size_t i = 0; i < shapes.size(); ++i) {
      kiriukhin::printShape(shapes.get(i), i + 1);
    }
    kiriukhin::printTotal(shapes.getArea(), shapes.getFrameRect());
  }
}

int main()
{
  try {
    kiriukhin::CompositeShape shapes = kiriukhin::makeShapes();
    kiriukhin::printInfo(shapes);
    const kiriukhin::ScaleInput input = kiriukhin::readScale();
    kiriukhin::scaleAbout(shapes, input.center, input.factor);
    kiriukhin::printInfo(shapes);
  } catch (const std::exception & e) {
    std::cerr << "Error: " << e.what() << '\n';
    return 1;
  }
  return 0;
}
