# Terminal Pong

A local two-player rally or a solo match against a computer opponent.
Use a POSIX terminal (Linux, macOS or WSL) at least 78 × 23 characters wide and tall.

```sh
g++ -std=c++17 -O2 -Wall -Wextra Pong.cpp -o pong
./pong          # two players
./pong --solo   # computer on the right
```

Press **Enter**, **Space** or **P** to start, pause or resume. Cyan uses **W/S**,
magenta uses **O/L**. Angle your returns by aiming for the paddle edges.
The ball speeds up on each return and resets after each point.
First to 15 wins. **R** starts a rematch after the final point. **Q** exits.

Check collisions, scoring and bounds with
`g++ -std=c++17 test.cpp -o pong-test && ./pong-test`.

[Русский](READMERU.md)
