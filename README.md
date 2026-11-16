_This project has been created as part of the 42 curriculum by vcoevert_

# Codexion

Codexion is the next iteration of philospers.<br>
It demonstrates a worst case scenario of threads fighting over resources to stay alive.<br>

## scheduleridea
coder wants to compile:
	lock coder schedule mutex
	check if both dongles are being used or have queue:
		put self in queues
		unlock schedule mutex and wait on schedule cond for burnout ms
		wake up and lock schedule mutex
		if response:
			if both dongles are not being used and first in queue:
				start compiling
			else:
				unlock schedule mutex and wait on schedule cond for burnout ms
				wake up and lock schedule mutex
				if response:
					start compiling
				else:
					die
		else:
			die
	else:
		remove self from dongle queues
        lock dongle mutex
		start compiling
		start timer thread
		unlock both dongles

timer thread gets created:
	locks dongle
	while not gameover:
		unlocks dongle and awaits wake condition
		wakes up and locks dongle
		sleeps cooldown ms
		if queue:
            lock coder schedule mutex
			wake up coder
            unlock coder schedule mutex

dongle check logic:
    if even (has to be done with bitwise operand):
        lock right dongle status mutex
        if used or has queue and not first in queue:
            put self in queue
            unlock right dongle status mutex
        lock left dongle status mutex
        if used or in queue and not first in queue:
            put self in queue
            unlock left and right donle status mutex
        if both dongles locked:
            return true
        else
            reutrn false
    else:
        same thing but left dongle first

## sources

My peers!!!! Including but not limited to:

- ivan-der
- maavan-d
- mgroos
- mshulgin
- odschreu

https://www.man7.org/linux/man-pages/man3/pthread_create.3.html
https://www.geeksforgeeks.org/c/multithreading-in-c/
https://www.man7.org/linux/man-pages/man3/pthread_cond_init.3.html
https://www.man7.org/linux/man-pages/man3/time_t.3type.html
https://stackoverflow.com/questions/35953886/include-path-directory#35954197
https://stackoverflow.com/questions/39002052/how-can-i-print-to-standard-error-in-c-with-printf
https://stackoverflow.com/questions/3220277/what-do-the-makefile-symbols-and-mean
https://csresources.github.io/SystemProgrammingWiki/SystemProgramming/Deadlock,-Part-2:-Deadlock-Conditions/
https://codexion-visualizer.sacha-dev.me/
https://github.com/dotijger/codexion
https://www.geeksforgeeks.org/c/bitwise-operators-in-c-cpp/
https://www.geeksforgeeks.org/dsa/heap-sort/
