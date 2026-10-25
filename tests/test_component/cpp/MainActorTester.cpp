#include "pch.h"
#include "MainActorTester.h"
#include "MainActorTest/MainActorTester.g.cpp"

namespace winrt::test_component::MainActorTest::implementation
{
    MainActorTester::MainActorTester(winrt::test_component::MainActorTest::IMainActorImplementable const& impl)
        : m_impl(impl)
    {
    }

    int32_t MainActorTester::CallTransform(int32_t value)
    {
        return m_impl.Transform(value);
    }

    void MainActorTester::Subscribe()
    {
        m_namedToken = m_impl.NamedImplEvent([this](int32_t value)
        {
            m_count++;
            m_lastValue = value;
        });
        m_genericToken = m_impl.GenericImplEvent([this](Windows::Foundation::IInspectable const&, Windows::Foundation::IInspectable const& args)
        {
            m_count++;
            if (auto simple = args.try_as<test_component::MainActorTest::MainActorSimple>())
            {
                m_lastValue = simple.Value();
            }
        });
    }

    void MainActorTester::Unsubscribe()
    {
        m_impl.NamedImplEvent(m_namedToken);
        m_impl.GenericImplEvent(m_genericToken);
    }

    int32_t MainActorTester::Count()
    {
        return m_count;
    }

    int32_t MainActorTester::LastValue()
    {
        return m_lastValue;
    }
}
