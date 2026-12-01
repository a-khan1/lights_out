# Host side tests

Unit tests for `include/game_logic.h`, which holds the Lights Out move logic without any hardware access. They run on a PC and need only `gcc` and `make`.

```
make -C tests_host     # run from the firmware/ folder
```

The checks cover corner, edge and center moves, move order, out of range input, and that a scrambled grid can be solved by repeating the scramble moves.
