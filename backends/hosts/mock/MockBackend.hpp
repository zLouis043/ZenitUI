#pragma once

// @backend_name     Mock (Headless)
// @backend_target   ZenitUI::MockBackend
// @backend_role     Deterministic headless backend & test fixture (no GPU/window)
// @backend_features Configurable (Effects, NestedTargets, TargetSubRect)
// @backend_classes  ZenitUI::Test::MockBackend ZenitUI::Test::MockPlatform ZenitUI::Test::MockGpuBackend ZenitUI::Test::MockRenderer ZenitUI::Test::MockAssetProvider ZenitUI::Test::Env

/**
 * \file MockBackend.hpp
 * \brief Aggregation header for the headless mock backend (`MockPlatform`,
 *        `MockGpuBackend`, `MockRenderer`, `MockAssetProvider`, `MockBackend`)
 *        and RAII test harness (`ZenitUI::Test::Env`).
 */

#include "ZenitUI.hpp"
#include "Backend.hpp"
#include "MockPlatform.hpp"
#include "MockRenderer.hpp"
#include "MockAssetProvider.hpp"

#include <memory>

namespace ZenitUI::Test
{
	/** \addtogroup grp_backends
	 *  @{
	 */

	/**
	 * \struct Env
	 * \ingroup grp_backends
	 * \brief Scoped test fixture that binds `MockRenderer`, `MockPlatform`,
	 *        and `MockAssetProvider` into `UIContext` and restores clean state
	 *        on destruction.
	 */
	struct Env
	{
		MockRenderer renderer;
		MockPlatform platform;
		MockAssetProvider assets;
		UIContext ctx;

		Env();
		~Env();

		void reset();
		void frame(std::shared_ptr<Layout> root, float dt = 1.0f / 60.0f);
		void click(std::shared_ptr<Layout> root, Vec2 pos);
	};

	/**
	 * \class MockBackend
	 * \ingroup grp_backends
	 * \brief Headless `IBackend` host wrapping `MockPlatform`, `MockRenderer`
	 *        (`MockGpuBackend`), and `MockAssetProvider`.
	 */
	class MockBackend final : public IBackend
	{
	public:
		MockPlatform mockPlatform;
		MockRenderer mockRenderer;
		MockAssetProvider mockAssets;
		float fixedDt{1.0f / 60.0f};
		int maxFrames{1};

		bool init(const WindowConfig &config) override;
		void shutdown() override;
		bool pollFrame() override;
		float deltaTime() const override;
		void beginDraw(Color clearColor) override;
		void endDraw() override;
		std::string_view name() const override;

		IPlatform &platform() override;
		IGpuBackend &gpuBackend() override;
		Renderer &renderer() override;
		IAssetProvider &assets() override;

	private:
		int framesPolled_{0};
		bool running_{false};
	};

	/** @} */
} // namespace ZenitUI::Test