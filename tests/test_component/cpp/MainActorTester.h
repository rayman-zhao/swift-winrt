#pragma once
#include "MainActorTest/MainActorTester.g.h"

namespace winrt::test_component::MainActorTest::implementation
{
    struct MainActorTester : MainActorTesterT<MainActorTester>
    {
        MainActorTester() = default;

        MainActorTester(winrt::test_component::MainActorTest::IMainActorImplementable const& impl);
        int32_t CallTransform(int32_t value);
        void Subscribe();
        void Unsubscribe();
        int32_t Count();
        int32_t LastValue();

    private:
        winrt::test_component::MainActorTest::IMainActorImplementable m_impl{ nullptr };
        winrt::event_token m_namedToken;
        winrt::event_token m_genericToken;
        int32_t m_count{};
        int32_t m_lastValue{};
    };
}
namespace winrt::test_component::MainActorTest::factory_implementation
{
    struct MainActorTester : MainActorTesterT<MainActorTester, implementation::MainActorTester>
    {
    };
}
