#include "AsciiRenderer.h"

#include <numeric>
#include <numbers>
#include <algorithm>
#include "Shapes.h"
#include "VecFuncs.h"
#define NOMINMAX
#include <Windows.h>

static constexpr std::string_view RENDER_CHARS = ".,-~:;=!*#$@";
static constexpr char FILL_CHAR = ' ';

AsciiRenderer::AsciiRenderer(const AsciiRendererSpec& spec) :
	m_ScreenWidth {spec.width},
	m_ScreenHeight {spec.height},
	m_Camera {spec.cameraSpec},
	m_Out {spec.out},
	m_Screen (m_ScreenWidth * m_ScreenHeight, FILL_CHAR),
	m_DepthBuffer (m_ScreenWidth * m_ScreenHeight, std::numeric_limits<float>::max())
{
	HANDLE out = GetStdHandle(STD_OUTPUT_HANDLE);

	CONSOLE_CURSOR_INFO     cursorInfo;

	GetConsoleCursorInfo(out, &cursorInfo);
	cursorInfo.bVisible = false;
	SetConsoleCursorInfo(out, &cursorInfo);
}

void AsciiRenderer::ClearLights()
{
	m_Lights.clear();
}

void AsciiRenderer::BeginRender()
{
	std::fill(m_Screen.begin(), m_Screen.end(), FILL_CHAR);
	std::fill(m_DepthBuffer.begin(), m_DepthBuffer.end(), std::numeric_limits<float>::max());
}

Vec2i AsciiRenderer::NDCToScreen(Vec2f ndc) const
{
	return
	{
		std::clamp(static_cast<int>((ndc.x + 1.0f) / 2.0f * m_ScreenWidth), 0, m_ScreenWidth - 1),
		std::clamp(static_cast<int>((1.0f - ndc.y) / 2.0f * m_ScreenHeight), 0, m_ScreenHeight - 1)
	};
}

float AsciiRenderer::GetBrightness(const Vec3f& p, const Vec3f& n) const
{
	float result = 0.0f;
	for (const auto& light : m_Lights)
	{
		result += light->GetIntensity(p, n);
	}
	return result;
}

char AsciiRenderer::GetCharFromBrightness(float brightness) const
{
	size_t i = static_cast<size_t>(brightness * RENDER_CHARS.size());
	if (i >= RENDER_CHARS.size())
		i = RENDER_CHARS.size() - 1;

	return RENDER_CHARS[i];
}

void AsciiRenderer::Present()
{
	m_Out.write("\x1b[H", 3);
	for (int y = 0; y < m_ScreenHeight; y++)
	{
		m_Out.write(m_Screen.data() + m_ScreenWidth * y, m_ScreenWidth);
		m_Out.put('\n');
	}
}