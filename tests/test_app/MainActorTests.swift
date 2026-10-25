import Foundation
import test_component
import WindowsFoundation
import XCTest

@MainActor
class MyMainActorImplementable : IMainActorImplementable {
    @EventSource<MainActorNamedDelegate> var namedImplEvent: Event<MainActorNamedDelegate>
    // test_component shadows WindowsFoundation.EventHandler with a @MainActor flavor for
    // events projected from its namespaces, so qualify the original if it's ever needed here
    @EventSource<test_component.EventHandler<Any?>> var genericImplEvent: Event<test_component.EventHandler<Any?>>

    func transform(_ value: Int32) throws -> Int32 { value * 3 }

    func fireNamed(_ value: Int32) {
        try! _namedImplEvent.invoke(value)
    }

    func fireGeneric(_ value: Int32) {
        let payload = MainActorSimple()
        payload.value = value
        try! _genericImplEvent.invoke(nil, payload)
    }
}

class MainActorTests : XCTestCase {
  public func testMainActorClassMembers() throws {
    try MainActor.assumeIsolated {
      let simple = MainActorSimple()
      simple.value = 5
      XCTAssertEqual(simple.value, 5)

      // structs in a main-actor namespace stay plain Sendable values
      simple.payload = MainActorPayload(value: 3)
      XCTAssertEqual(simple.payload.value, 3)
    }
  }

  public func testMainActorNamedEvent() throws {
    try MainActor.assumeIsolated {
      let simple = MainActorSimple()
      var received: Int32 = 0
      // the handler closure is @MainActor, so captured state needs no lock or box
      let disposable = simple.namedEvent.addHandler { value in
        received = value
      }
      try simple.fireNamedEvent(42)
      XCTAssertEqual(received, 42)

      disposable.dispose()
      try simple.fireNamedEvent(1)
      XCTAssertEqual(received, 42)
    }
  }

  public func testMainActorShadowedGenericEvent() throws {
    try MainActor.assumeIsolated {
      let simple = MainActorSimple()
      var fired = 0
      var lastValue: Int32? = nil
      // EventHandler is re-typed as a @MainActor closure by the projection; the
      // payload is the sender itself so the value round-trips through boxing
      let disposable = simple.genericEvent.addHandler { _, args in
        fired += 1
        lastValue = (args as? MainActorSimple)?.value
      }
      try simple.fireGenericEvent(7)
      XCTAssertEqual(fired, 1)
      XCTAssertEqual(lastValue, 7)

      disposable.dispose()
    }
  }

  public func testMainActorComposableOverride() throws {
    try MainActor.assumeIsolated {
      @MainActor
      final class Derived : MainActorComposable, @unchecked Sendable {
        var calls = 0
        override func onCompute(_ input: Int32) throws -> Int32 {
          calls += 1
          return input * 2
        }
      }

      let derived = Derived()
      // Compute dispatches virtually to the Swift override through the overrides vtable
      let result = try derived.compute(21)
      XCTAssertEqual(result, 42)
      XCTAssertEqual(derived.calls, 1)
    }
  }

  public func testMainActorInterfaceImplementation() throws {
    try MainActor.assumeIsolated {
      let impl = MyMainActorImplementable()
      let tester = MainActorTester(impl)

      // C++ calls through the @MainActor interface into Swift
      XCTAssertEqual(try tester.callTransform(14), 42)

      // Swift raises events through EventSource; C++ observes them
      try tester.subscribe()
      impl.fireNamed(7)
      impl.fireGeneric(9)
      XCTAssertEqual(tester.count, 2)
      XCTAssertEqual(tester.lastValue, 9)

      try tester.unsubscribe()
      impl.fireNamed(1)
      XCTAssertEqual(tester.count, 2)
    }
  }
}

nonisolated(unsafe) var mainActorTests: [XCTestCaseEntry] = [
  testCase([
    ("testMainActorClassMembers", MainActorTests.testMainActorClassMembers),
    ("testMainActorNamedEvent", MainActorTests.testMainActorNamedEvent),
    ("testMainActorShadowedGenericEvent", MainActorTests.testMainActorShadowedGenericEvent),
    ("testMainActorComposableOverride", MainActorTests.testMainActorComposableOverride),
    ("testMainActorInterfaceImplementation", MainActorTests.testMainActorInterfaceImplementation),
  ])
]
