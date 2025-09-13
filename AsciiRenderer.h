#pragma once

#include <vector>
#include <iostream>
#include <memory>
#include <type_traits>
#include "Transform.h"
#include "Camera.h"
#include "Light.h"
#include "Shapes.h"
#include "Vec2.h"
#include "VecFuncs.h"
#include "Vec3.h"

class Camera;

struct AsciiRendererSpec
{
	int width;
	int height;
	
	CameraSpec cameraSpec;

	std::ostream& out;
};

class AsciiRenderer
{
public:
	explicit AsciiRenderer(const AsciiRendererSpec& spec);

	template <typename T>
	requires std::is_base_of_v<ILight, T>
	void AddLight(const T& light);

	void ClearLights();

	void BeginRender();

	template <typename T>
	void DrawParametricSurface(const ParametricSurface<T>& surface, const Transform& transform = Transform::Identity());

	//void DrawTriangle(const Triangle& triangle, const Transform& transform = Transform::Identity());

	void Present();

private:
	Vec2i NDCToScreen(Vec2f ndc) const;

	float GetBrightness(const Vec3f& p, const Vec3f& n) const;

	char GetCharFromBrightness(float brightness) const;

private:
	Camera m_Camera;

	int m_ScreenWidth;
	int m_ScreenHeight;

	std::vector<char> m_Screen;
	std::vector<float> m_DepthBuffer;

	std::vector<std::unique_ptr<ILight>> m_Lights{};

	std::ostream& m_Out;
};

template <typename T>
requires std::is_base_of_v<ILight, T>
inline void AsciiRenderer::AddLight(const T& light)
{
	auto _light = std::make_unique<T>(light);

	m_Lights.push_back(std::move(_light));
}

template <typename T>
inline void AsciiRenderer::DrawParametricSurface(const ParametricSurface<T>& surface, const Transform& transform)
{
	for (auto [pLocal, nLocal] : surface)
	{
		const Vec3f pWorld = transform.ApplyPoint(pLocal);
		const Vec3f pView = m_Camera.WorldToView(pWorld);
		const Vec2f pProj = m_Camera.ViewToNDC(pView);

		if (pProj.x < -1.0f || pProj.x > 1.0f || pProj.y < -1.0f || pProj.y > 1.0f)
			continue;

		const Vec2i pScreen = NDCToScreen(pProj);

		const size_t i = pScreen.y * m_ScreenWidth + pScreen.x;

		if (m_DepthBuffer[i] <= pView.z)
			continue;

		const Vec3f nWorld = Normalize(transform.ApplyNormal(nLocal));

		const float brightness = GetBrightness(pWorld, nWorld);
		const char c = GetCharFromBrightness(brightness);

		m_DepthBuffer[i] = pView.z;
		m_Screen[i] = c;
	}
}