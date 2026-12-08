#pragma once

#include "ActorLayout.hpp"
#include "UnityStageRuntime.hpp"
#include <GakuBurstBridge.h>

namespace GakuStage {

// The public Bridge ABI has no authored Timeline clock or Swing probes.
// Keep native actor evaluation on the game's normal path.
class StageSwingTime {
public:
    struct Actor { void* player{}; bool imported{}; };

    static int Preflight(const std::wstring&) { return GBB_E_UNAVAILABLE; }
    void CastChanged() {}
    bool FindJobs(UnityIl2CppBridge&, const std::array<Actor, nativeActorSlots>&, const std::wstring&) { return false; }
    float Delta(double, bool, bool) { return 0.f; }

    template <class Evaluate>
    bool SamplePose(Evaluate) { return false; }

    template <class Evaluate>
    bool Sample(float, Evaluate evaluate, bool) { return evaluate(); }

    std::string Report() const { return R"({"status":"unavailable"})"; }
};

class StageFirstEvaluation {
public:
    bool Arm(int, bool, float) { return false; }
    int PendingActor() const { return 0; }
    void InspectGraphs(UnityIl2CppBridge&, void*, void*, void*, const std::wstring&, bool) {}
    void Prepare(UnityIl2CppBridge&, void*) {}
    void Begin(UnityIl2CppBridge&, GbbContext, const std::wstring&) {}
    void Finish(UnityIl2CppBridge&, bool) {}
    void Clear(UnityIl2CppBridge&) {}
    void BindingFailed(UnityIl2CppBridge&) {}
    std::string Report() const { return R"({"status":"unavailable"})"; }
};

class StageSwingProbe {
public:
    bool Arm(int, double, double, int, const std::wstring&, bool) { return false; }
    int Actor() const { return 0; }
    bool Active() const { return false; }
    void Stop(UnityIl2CppBridge&, const char*) {}
    void BeforeEvaluate(UnityIl2CppBridge&, void*, void*, double, bool) {}
    void AfterTimeline(UnityIl2CppBridge&, void*) {}
    void BeforeReset(UnityIl2CppBridge&) {}
    void AfterEvaluate(UnityIl2CppBridge&, void*) {}
    std::string Report(size_t, size_t) const { return R"({"status":"unavailable"})"; }
};

class StageMotionBridge {
public:
    void ClearSlot(UnityIl2CppBridge&, size_t) {}
    void ClearAll(UnityIl2CppBridge&, bool = false) {}
    void ClearForCast(UnityIl2CppBridge&, const std::array<int, nativeActorSlots>&) {}
    void Shutdown(UnityIl2CppBridge&) {}
    void Publish(UnityIl2CppBridge&, size_t, int, void*, void*, double, const std::wstring&) {}
    const char* Status(size_t) const { return "unavailable"; }
    GbbContext EvaluationContext(size_t, int) const { return 0; }
    std::string Inspect(size_t) const { return R"({"state":"unavailable"})"; }
};

} // namespace GakuStage
