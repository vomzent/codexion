_This project has been created as part of the 42 curriculum by vcoevert_

# Codexion

Codexion is a project based on the Dining Philospers Problem.<br>
It demonstrates a worst case scenario of threads fighting over resources to stay alive.<br>
In this program a number of coders sit behind a circular table.<br>
Each coder needs to periodically inject himself with two dongles and compile in order not to burn out.<br>
The problem: There are as many dongles as there are coders.<br>
Without communicating between eachother they need to avoid deadlock and try not to burn out.<br>
All coders have 4 states: Acquiring dongles, compiling, debugging and refactoring.<br>
In order to win they must all go through this cycle a set number of times.<br>

## Instruction

### Compilation
A Makefile is provided to help you compile the program.<br>
It contains the following targets:

| Target | Description |
|--|--|
| `codexion` | Makes the codexion program |
| `all` | Also makes the codexion program (default target) |
| `clean` | Deletes the objects folder |
| `fclean` | Deletes the objects folder and the codexion program |
| `re` | Recompiles the codexion program even when make doesn't detect any changes to the source files |

### Usage
Once the program has been compiled, the program need to be run using the following arguments:

| Argument | Description | Value |
|--|--|--|
| `number_of_coders` | The amount of coders and dongles | Positive signed integer your computer can hangle |
| `time_to_burnout` | The time in miliseconds it takes for a coder to burn out. | Positive signed integer |
| `time_to_compile` | The time in miliseconds a coder must take to compile (During compilation a coder must have two dongles)  | An integer between 0 and 1000 |
| `time_to_debug` | The time in miliseconds a coder must take to debug | An integer between 0 and 1000 |
| `time_to_refactor` | The time in miliseconds a coder must take to refactor | An integer between 0 and 1000 |
| `number_of_compiles_required` | The amount of times every coder has to compile before winning | A positive signed integer |
| `dongle_cooldown` | The time in miliseconds a dongle needs to cool down after being used | An integer between 0 and 1000 |
| `scheduler` | The policy used to decide which coder gets the dongle when 2 coders are waiting on the same dongle.<br>Must be either First In, First Out or Earliest Deadline First | either `fifo` or `edf` |

### Usage Example
```sh
./codexion 20 800 200 100 100 4 30 edf
```

## Resources

My peers!!!! Including but not limited to:

- embrugge
- ivan-der
- maavan-d
- mgroos
- mshulgin
- odschreu

https://www.man7.org/linux/man-pages/man3/pthread_create.3.html<br>
https://www.geeksforgeeks.org/c/multithreading-in-c/<br>
https://www.man7.org/linux/man-pages/man3/pthread_cond_init.3.html<br>
https://www.man7.org/linux/man-pages/man3/time_t.3type.html<br>
https://stackoverflow.com/questions/35953886/include-path-directory#35954197<br>
https://stackoverflow.com/questions/39002052/how-can-i-print-to-standard-error-in-c-with-printf<br>
https://stackoverflow.com/questions/3220277/what-do-the-makefile-symbols-and-mean<br>
https://csresources.github.io/SystemProgrammingWiki/SystemProgramming/Deadlock,-Part-2:-Deadlock-Conditions/<br>
https://codexion-visualizer.sacha-dev.me/<br>
https://github.com/dotijger/codexion<br>
https://www.geeksforgeeks.org/c/bitwise-operators-in-c-cpp/<br>
https://www.geeksforgeeks.org/dsa/introduction-to-min-heap-data-structure/<br>
https://www.geeksforgeeks.org/dsa/heap-sort/<br>
https://www.geeksforgeeks.org/html/markdown-tables/<br>

### NO AI WAS USED IN THE MAKING OF THIS PROJECT
The code and this readme are handcrafted :)<br>
Made with a lot of thinking (philosphing if you will), sleepless nights, imposter syndrome and most importantly love :)<br>

## Blocking cases handled

### Deadlock prevention
Deadlock happens when all four of Coffman Conditions are met:
- Mutual Exclusion (the thread needs exclusive acces to the resource and can't share it)
- Circular Wait (thread 1 waits for thread 2, which waits for thread 3, which waits for thread 1)
- Hold and Wait (a thread first grabs one resource, then has to wait for another resource to become available)
- No pre-emption (a thread cannot have its resource taken away from it once it's acquired)

The Dining Philospers Problem has all four of these conditions unless you design a clever way to break any of them.<br>
My solution breaks the 2nd one. All coders cannot just go for whatever dongle is available first, they have to do it in a specific order.<br>
I force odd numbered coders to pick up the dongle to their right left first, and even numbered coders to pick up the dongle on their right first.<br>

### Starvation prevention
In the original version of this project i had no starvation prevention other than the subject required far arbitration under the scheduler.<br>
This however often caused burnout when a lot of coders (200) were present. As one singular coder could keep a whole chain of coders waiting for dongles.<br>
To be more complient with the evaluation sheet, a staggered start was added. Odd numbered coders now wait half the compile time before trying to acquire donges.<br>
This sadly creates more uniform and samey output. But it is what it is.<br>

### Cooldown handling
I have one of the coolest ways of handling cooldown.<br>
For each dongle creates a thread. These threads sleeps on a condition variable called `cooldown_activate`.<br>
Once they've been woken up by this condition variable. They check if the simulation is done and if not, lock the same `use_mutex` the coders use and start sleeping again for `cooldown_ms`.<br>
To a coder, this will look the same as though the dongle is in use by another coder. And they put themselves in the dongle's queue.<br>
Once the dongle wakes up. It will mark itself as available and wake up the coder that's entitled to it the first.<br>

### Precise burnout detection
Burnout detection is handled by each coder themselves.<br>
There is no contiously running thread that keeps checking the coders constantly while wasting CPU time.<br>
Instead before each coder starts sleeping during their state, they first check if theyll burn out before the end of the state and if so sleep only until they'd burn out.<br>
This ensures the thread wakes up in time to print the burnout message themselves.<br>

### Log serialization
They are using a fancy and slightly wrong term for this. Taken literally this would be taking the logs and turning them into JSON, XML and such.<br>
But what they mean is the log outputs not printing through one another on the stdout.<br>
Whenever a coder wants to print output to the terminal they first acquire the the shared mutex.<br>
Because only one coder can acquire this mutex at a time the others are forced to wait with printing until it's their turn to acquire the mutex.<br>

## Thread Synchronization Mechanisms
Mutexes and Condition variables are both used to prevent race conditions and to have coders sleep while waiting on dongles.<br>
For example everything inside shared, that being the stdout printer and the game state, are protected by the shared_lock mutex.<br>
This prevents a coder reading the game state while the game state changes. For example when a coder burns out and it's gameover.<br>
The shared_lock is also used to prevent the coders from starting the simulation before all threads have spun up and initialized.<br>

### How mutexes work
Mutexes are useful for ensuring threads don't acces the same variables at the same time.<br>
A mutex must be created by using `pthread_mutex_init`. Once it's created it can be locked using `pthread_mutex_lock`.<br>
Locking a mutex blocks the thread from executing code until the thread acquires the mutex.<br>
It's comparable to a table with one seat. Instead of each coder grabbing things and using things from the table whenever, we require the coder who wants to use the table to sit on the chair.<br>
Whenever the thread locks a mutex, they either acquire it (the chair is free and they sit on it) or the mutex is already acquired by another coder and the thread blocks (someone is sitting on the chair and they wait until they can sit).<br>

### How condition variables work
Condition variables are useful for making a thread sleep until another thread is done with something.<br>
With a mutex you can prevent two threads from using the same variables at the same time. but you don't get to decide who acquires the mutex first.<br>
With a condition variable you can make a thread sleep, waking up only when another thread calls `pthread_cond_signal`.<br>
In my codexion this mechanism is used to make coders sleep until a dongle signals the coder to acquire the dongle.<br>
