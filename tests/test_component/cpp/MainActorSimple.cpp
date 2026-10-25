#include "pch.h"
#include "MainActorSimple.h"
#include "MainActorTest/MainActorSimple.g.cpp"

namespace winrt::test_component::MainActorTest::implementation
{
    int32_t MainActorSimple::Value()
    {
        return m_value;
    }

    void MainActorSimple::Value(int32_t value)
    {
        m_value = value;
    }

    test_component::MainActorTest::MainActorPayload MainActorSimple::Payload()
    {
        return m_payload;
    }

    void MainActorSimple::Payload(test_component::MainActorTest::MainActorPayload const& value)
    {
        m_payload = value;
    }

    winrt::event_token MainActorSimple::NamedEvent(test_component::MainActorTest::MainActorNamedDelegate const& handler)
    {
        return m_namedEvent.add(handler);
    }

    void MainActorSimple::NamedEvent(winrt::event_token const& token) noexcept
    {
        m_namedEvent.remove(token);
    }

    winrt::event_token MainActorSimple::GenericEvent(Windows::Foundation::EventHandler<Windows::Foundation::IInspectable> const& handler)
    {
        return m_genericEvent.add(handler);
    }

    void MainActorSimple::GenericEvent(winrt::event_token const& token) noexcept
    {
        m_genericEvent.remove(token);
    }

    void MainActorSimple::FireNamedEvent(int32_t value)
    {
        m_namedEvent(value);
    }

    void MainActorSimple::FireGenericEvent(int32_t value)
    {
        m_value = value;
        m_genericEvent(nullptr, *this);
    }
}
