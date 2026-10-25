#include "pch.h"
#include "MainActorComposable.h"
#include "MainActorTest/MainActorComposable.g.cpp"

namespace winrt::test_component::MainActorTest::implementation
{
    int32_t MainActorComposable::OnCompute(int32_t input)
    {
        return input;
    }

    int32_t MainActorComposable::Compute(int32_t input)
    {
        return overridable().OnCompute(input);
    }
}
