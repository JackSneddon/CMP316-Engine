#include "Platform.h"

namespace Defenestrate
{
	class PlatformWindows final : public Platform
	{
	public:
		PlatformWindows();
		DISABLE_COPY_MOVE(PlatformWindows)
		~PlatformWindows();

	protected:
		virtual bool Init(const EngineConfig& conf) final;
		virtual void Shutdown() final;
		virtual void Update() final;
		virtual void PollEvents() final;
		virtual void SetOnWindowMoveCallback(std::function<void()> func) final;
	public:
		virtual float GetDeltaTime() final;
		virtual void CalculateDeltaTime() final;
		virtual float GetFixedTimestep() final;
		virtual bool ShouldDoFixedStep() final;
		virtual uint2 GetDesktopSize() final;
		virtual float GetDesktopAspectRatio() final;
		virtual float GetFPS();
	private:
		struct Impl;
		std::unique_ptr<Impl> impl;
		bool init = false;

		std::hash<std::string> hasher;

		// timings
		Clock::time_point previousTime;
		double fixedStep = 0.f;
		double timeAccumulator = 0.f;
		double deltaTime = 0.f;

		std::function<void()> windowMoveCallback;
		std::vector<std::function<void(void*)>> systemEventCallbacks;
	public: // Window management
		virtual WindowHandle MakeWindow(const WindowDesc& desc) final;
		virtual void DeleteWindow(const WindowHandle& handle) final;
		virtual void MoveWindow(const WindowHandle& handle, const int2& dir) final;
		virtual void MoveWindowTo(const WindowHandle& handle, const int2& pos) final;
		virtual int2 GetWindowPos(const WindowHandle& handle) final;
		virtual void* GetWindowRawHandle(const WindowHandle& handle) final;
		virtual uint2 WorldToDesktopCoords(const float3& world, const matrix& view, const matrix& proj) final;
		virtual float2 DesktopToWorldCoords(const float2& desktop, const matrix& view, const matrix& proj) final;
	public:
		virtual void SubscribeToSytemEvents(std::function<void(void*)> func) final;

	private:
		void MoveWindowInternal(const WindowHandle& handle, const int2& dir);
		void MoveWindowToInternal(const WindowHandle& handle, const int2& pos);
		void DeleteWindowInternal(const WindowHandle& handle);
	};
}