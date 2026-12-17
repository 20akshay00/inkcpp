// A hub a story comes back to forever. Each pattern here once grew the runtime's storage with every
// choice: see StackGrowth.cpp.
VAR visits = 0
-> hub

=== hub
// A temporary declared again on every visit
~ temp here = visits
Round {here}.
// A global changed after a line's end, while the runner looks ahead for glue
~ visits = visits + 1
// A thread that forks itself, with parameters, offering one choice per level
<- exits(3, -> hub)
+ [Wait] -> check -> hub
+ [Detour] -> detour -> hub

=== exits(n, -> next)
~ temp left = n - 1
{ n > 0:
    <- exits(left, next)
    + [Exit {n}] -> next
}
- -> DONE

=== check
Checking.
->->

// Every other time, returns and diverts in one step
=== detour
{ visits % 2 == 0:
    ->-> hub
}
->->
