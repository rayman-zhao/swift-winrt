#pragma once
#include "MainActorTest/MainActorSimple.g.h"

namespace winrt::test_component::MainActorTest::implementation
{
    struct MainActorSimple : MainActorSimpleT<MainActorSimple>
    {
        MainActorSimple() = default;

        int32_t Value();
        void Value(int32_t value);
        test_component::MainActorTest::MainActorPayload Payload();
        void Payload(test_component::MainActorTest::MainActorPayload const& value);

        winrt::event_token NamedEvent(test_component::MainActorTest::MainActorNamedDelegate const& handler);
        void NamedEvent(winrt::event_token const& token) noexcept;
        winrt::event_token GenericEvent(Windows::Foundation::EventHandler<Windows::Foundation::IInspectable> const& handler);
        void GenericEvent(winrt::event_token const& token) noexcept;
        void FireNamedEvent(int32_t value);
        void FireGenericEvent(int32_t value);

    private:
        int32_t m_value{};
        test_component::MainActorTest::MainActorPayload m_payload{};
        winrt::event<test_component::MainActorTest::MainActorNamedDelegate> m_namedEvent;
        winrt::event<Windows::Foundation::EventHandler<Windows::Foundation::IInspectable>> m_genericEvent;
    };
}
namespace winrt::test_component::MainActorTest::factory_implementation
{
    struct MainActorSimple : MainActorSimpleT<MainActorSimple, implementation::MainActorSimple>
    {
    };
}
