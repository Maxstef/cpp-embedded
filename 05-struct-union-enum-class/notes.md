# 05 · Custom types

[All chapters](../README.md) · [← Pointers and references](../04-pointers-and-references/notes.md)

## 05.1 · Group related values with struct

A raw ADC code of zero can be a valid measurement. A disconnected sensor might
still have a previous code in its buffer. Carry the validity flag together with
the code so callers can tell these cases apart.

```cpp
struct Reading {
    std::uint16_t raw;
    bool valid;
};

Reading current{1024, true};
Reading empty{};
```

- `Reading` names a type. The definition alone creates no sensor reading.
- `current` and `empty` are objects. Each has its own two data members.
- This simple struct is an aggregate. C++17 matches the initializers to members
  in declaration order. Here `empty{}` gives zero and false. A local
  `Reading sample;` would leave these members uninitialized.
- Members of a struct are public by default. Use `.` to access them.

### 1. Copy a reading

[Open the first example](examples/01-reading.cpp). Predict whether changing
`second.valid` affects `first.valid`. Would the same assignment copy a plain
JavaScript object?

```sh
mkdir -p build
clang++ -std=c++17 -Wall -Wextra -Wpedantic -g -O0 05-struct-union-enum-class/examples/01-reading.cpp -o build/01-reading
./build/01-reading
```

<details>
<summary>Expected output on this Mac and a possible layout</summary>

```text
First: 1024, valid: true
Second: 1024, valid: false
Member bytes: 3
Object bytes: 4

Offset      0       1       2       3
         ┌───────────────┬───────┬─────────┐
         │      raw      │ valid │ padding │
         └───────────────┴───────┴─────────┘
```

The generated copy constructor copies each member. Here both members hold
values. In JavaScript, assigning an object to another variable shares the
object. In C++, copying a pointer member would also copy just its address.

The extra byte in this layout keeps successive objects aligned in an array.
Member sizes, alignment and padding depend on the target. Use `sizeof(Reading)`
for the array stride in bytes. A hardware packet may specify a different layout.

</details>

### 2. Choose between a copy and shared access

[Open the second example](examples/02-reading-access.cpp). Trace the writes
before running. Which object does each name reach?

```text
snapshot                 current ◄──── selected
[raw | valid]            [raw | valid]    pointer
                            ▲
                            └── sample inside invalidate
```

| Expression or parameter | Meaning |
| --- | --- |
| `Reading snapshot = current;` | Create a separate object with copied members |
| `Reading& sample` | Use the caller's object directly |
| `const Reading& sample` | Read the caller's object through a read-only reference |
| `Reading* selected = &current;` | Store the address of current |
| `selected->raw` | Access the same member as `(*selected).raw` |

The arrow requires a valid pointer to a live object. Use parentheses in
`(*selected).raw` because the dot binds more tightly than unary `*`.

```sh
mkdir -p build
clang++ -std=c++17 -Wall -Wextra -Wpedantic -g -O0 05-struct-union-enum-class/examples/02-reading-access.cpp -o build/02-reading-access
./build/02-reading-access
```

<details>
<summary>Expected output and debugger experiment</summary>

```text
Current: 2048, valid: false
Snapshot: 1024, valid: true
```

Break on `selected->raw = 2048;`. Watch `current`, `snapshot` and `*selected`.
Step over the write and into `invalidate`. Compare `&sample` with `&current`
by selecting the corresponding frames in Call Stack.

</details>

## 05.2 · Model device states with enum class

A struct groups values that coexist. An enumeration gives names to alternatives
for one value. A device can store its current state alongside a sensor flag.

```cpp
enum class State : std::uint8_t { Idle, Running, Fault };
State state = State::Idle;
```

Here the enumerators have values 0, 1 and 2. An explicit value resets the
sequence, so in `{ Ok = 0, Timeout = 10, Busy }`, Busy is 11.

| Property | Unscoped enum | Scoped enum class |
| --- | --- | --- |
| Name at namespace scope | `Running` | `State::Running` |
| Implicit integer conversion | Allowed | Requires an explicit cast |
| Fixed underlying type | Optional | Defaults to int unless specified |

### 1. Same numeric code, different meaning

[Motor and pump example](examples/03-enum.cpp). Both devices use code 1 for
Running. Predict whether their states can be compared directly.

```sh
mkdir -p build
clang++ -std=c++17 -Wall -Wextra -Wpedantic -g -O0 05-struct-union-enum-class/examples/03-enum.cpp -o build/03-enum
./build/03-enum
```

<details>
<summary>Expected output and type rules</summary>

```text
Legacy code: 1
Motor code: 1
Pump code: 1
Motor state bytes: 1
```

Motor and Pump are distinct scoped types. The compiler rejects a direct comparison.
Use an explicit conversion for numeric output. Casting to int also avoids printing
a byte as a character.

</details>

### 2. State transitions

[Device example](examples/04-device-state.cpp). A state machine selects an
action using the current state and an input. Each call to tick examines the
state once. A break exits the switch. Changing the state does not restart it.

```text
Idle ── sensor OK ──► Running ── sensor failure ──► Fault
                                                    │
                                      stays until explicit reset
```

Predict the final state when the sensor recovers. The example has no reset action.

```sh
mkdir -p build
clang++ -std=c++17 -Wall -Wextra -Wpedantic -g -O0 05-struct-union-enum-class/examples/04-device-state.cpp -o build/04-device-state
./build/04-device-state
```

<details>
<summary>Expected output and transition rule</summary>

```text
Idle
Running
Fault
Fault
```

Fault remains active because its case leaves the state unchanged. This is a
design choice in tick. The enumeration itself imposes no transition rules.

</details>

### Reading a code from a device

A fixed underlying type specifies the representation. It does not validate
incoming bytes. With the State definition above, `static_cast<State>(99)`
produces an unnamed value. Check external codes before treating them as
recognized states. Assign explicit numbers when a protocol defines the codes.

## Check yourself

<details>
<summary>1. Can a zero reading be valid?</summary>

Yes. Check the validity flag independently of the raw value.

</details>

<details>
<summary>2. How would changing the copy to <code>Reading&amp; snapshot = current;</code> affect the second example?</summary>

Both names would refer to the same object. Both reports would show 2048 and false.

</details>

<details>
<summary>3. Why might ten readings require 40 bytes when their members add up to 30?</summary>

Each array element includes its own padding. On the tested Mac, each Reading occupies four bytes.

</details>

<details>
<summary>4. Why can two scoped enums both have a member called Idle?</summary>

Each name belongs to its own scope, such as `Motor::Idle` or `Pump::Idle`.

</details>

<details>
<summary>5. Does a one-byte State guarantee a one-byte Device?</summary>

No. The struct contains another member and may include padding.

</details>

<details>
<summary>6. What happens if a case changes the state and omits break?</summary>

Unless another statement transfers control, execution falls through to the next case in source order. The switch expression is not evaluated again.

</details>
