# C++20 market-data replay

A single-threaded engine reconstructs one instrument's limit order book from an ordered sequence of in-memory events. The feed identifies the resting order for each execution. Crossed quotes can remain in the book until the feed changes them.

## Build and run the tests

Use Make and a C++20 compiler. The Makefile defaults to clang++.

```sh
make clean && make test
```

The four executables test orders, the order book, event representation and replay. Assertions must be enabled. The replay examples run through the test suite. The separate market executable calculates spreads and midpoints.

To run just the replay fixture after a clean build, use `make testreplayengine && ./testreplayengine`.

## Replay contract

Start with an empty OrderBook. Inject it by reference into one ReplayEngine and keep the book alive for the session. Route all updates through that engine. A second engine would have independent sequence and ID history.

- Prices are integer cents. Prices, quantities in units and order IDs range from 1 through INT_MAX. The input supplies either Buy or Sell.
- Sequence numbers range from 1 through UINT64_MAX. They must exceed the last accepted sequence. Gaps are allowed.
- Add creates a resting order. An accepted ID stays reserved for the session, including after cancellation or a full execution.
- Cancel removes the entire remaining order. Execute reduces the specified order by a positive quantity and removes it at zero.
- Duplicate IDs, unknown targets, overfills, invalid numeric fields and stale sequences are rejected. A rejected event leaves the book and replay history unchanged. A corrected event may reuse a rejected sequence if it still exceeds the last accepted sequence.

ReplayEngine::replay accepts a std::span<const Event>. Keep its backing storage valid throughout the call. Each batch returns processed, accepted and rejected counts. Ordinary rejections allow replay to continue. Unexpected exceptions propagate and earlier accepted events remain applied.

## Example

The mixed fixture in testreplayengine.cpp processes 11 events. It accepts 8 and rejects a duplicate execution sequence, an unknown cancellation and reuse of a filled ID. The last accepted sequence is 10.

| ID | Side | Price in cents | Remaining units |
|---|---|---:|---:|
| 101 | Buy | 100 | 30 |
| 102 | Sell | 105 | 20 |

## Design and cost

Order enforces individual lifecycle rules. OrderBook owns a vector of active orders in arrival order. ReplayEngine dispatches the event variant, tracks the last accepted sequence and stores historical IDs in an unordered set.

For n active orders and h accepted IDs, assuming average hash costs, add, cancel and execute each take O(n + 1) time in the worst position. A successful add scans for duplicates even with spare vector capacity. Each best-price or best-quantity query scans the vector. An empty side yields an empty optional price and zero quantity. FIFO queries scan in arrival order and return k IDs using O(k) output space.

History uses O(h) space. The vector can retain capacity after erasures. The batch loop uses O(1) local space. CSV input, an indexed implementation and performance benchmarks remain future work.

## Sanitizer build

```sh
make clean
make test CXXFLAGS="-std=c++20 -Wall -Wextra -Wpedantic -Wshadow -g -O1 -fsanitize=address,undefined -fno-omit-frame-pointer -fno-sanitize-recover=all"
```

Clean again before switching flags. The Makefile tracks source and header timestamps and may otherwise reuse objects from the previous build.
