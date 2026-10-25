#pragma once
#include "MainActorTest/MainActorComposable.g.h"

namespace winrt::test_component::MainActorTest::implementation
{
    struct MainActorComposable : MainActorComposableT<MainActorComposable>
    {
        MainActorComposable() = default;

        virtual int32_t OnCompute(int32_t input);
        int32_t Compute(int32_t input);
    };
}
namespace winrt::test_component::MainActorTest::factory_implementation
{
    struct MainActorComposable : MainActorComposableT<MainActorComposable, implementation::MainActorComposable>
    {
    };
}
