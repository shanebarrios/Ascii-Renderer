#include "AsciiRenderer.h"
#include "Light.h"
#include "Shapes.h"
#include "Transform.h"

#include <iostream>
#include <numbers>
#include <chrono>

int main()
{
    const AsciiRendererSpec spec
    {
        .width = 100,
        .height = 50,
        .cameraSpec =
        {
            .pos = {0.0f, 0.0f, 8.0f},
            .forward = {0.0f, 0.0f, -1.0f},
            .aspect = 1.0f,
            .vFov = 45.0f,
            .near = 0.1f,
            .far = 1000.0f
        },
        .out = std::cout
    };

    AsciiRenderer renderer{spec};

    const PointLight pointLight{ {0.0f, 5.0f, 10.0f}, 1.0f};
    const Donut donut{ 1.0f, 2.0f };
    const Sphere sphere{ 1.0f };
    const Disk disk{ 1.0f };
    const OpenCylinder cylinder{ 1.0f, 5.0f };
    const Rectangle rectangle{ 10.0f, 5.0f };
    const OpenCone cone{ 5.0f, 1.0f };

    const Transform diskTransform = Transform::Translate({ 0.0f, 0.0f, 5.0f });

    renderer.AddLight(pointLight);

    while (true)
    {
        auto now = std::chrono::steady_clock::now();
        auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(now.time_since_epoch()).count();

        const Transform t = 
            Transform::Translate({0.0f, std::sinf(ms * 0.001f) + 1.0f, 0.0f}) * 
            Transform::Rotate({1.0f, 1.0f, 1.0f}, ms * 0.001f);

        renderer.BeginRender();
        renderer.DrawParametricSurface(cone, t);
        renderer.DrawParametricSurface(disk, t * diskTransform);
        renderer.Present();
    }
}
