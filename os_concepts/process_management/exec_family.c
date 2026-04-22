/*
 * File: exec_family.c
 * Author: PS
 * Date: 2026-04-12
 * Description: Demonstrates the use of the exec() family of functions,
 *              specifically execl(), for process replacement. Includes extensive
 *              documentation on exec concepts, naming conventions, and function
 *              usages (l, v, p, e suffixes).
 */

#include <stdio.h>
#include <unistd.h>

int main() {
  printf("Before exec()\n");

  execl("/bin/ls", "ls", "-l", NULL);

  // Only runs if exec fails
  printf("Exec failed\n");

  return 0;
}

/*
The exec family of functions is one of the most powerful concepts in UNIX/Linux
systems programming. While fork() creates a duplicate of the current process,
exec() replaces the current process with a totally new program.

Think of fork() as cloning yourself, and exec() as changing your identity
entirely.

1. Core Concept: Process Replacement

When you call an exec function:

The current executable code is wiped out.

The new program is loaded into the same Process ID (PID).

The stack, heap, and data segments are replaced.

Crucial: The code following the exec call in your C file will never execute
unless the exec call fails.

2. Decoding the Suffixes (The Mnemonic)

The names seem confusing (execl, execvp, etc.), but they follow a strict naming
convention based on how they handle Arguments and the Environment.

Suffix	Meaning	Technical Detail
l	List	Arguments are passed one-by-one as a comma-separated list.
v	Vector	Arguments are passed as an array (vector) of strings (char *argv[]). 
p	Path	Searches the PATH environment variable. You don't needthe full path (e.g., just "ls"). 
e	Environment	Allows you to provide a custom environment variable array (envp).

3. Deep Dive into the Functions

A. The l (List) Family: execl, execlp, execle

Use these when you know exactly how many arguments you are passing at compile
time.

execl("/bin/ls", "ls", "-l", NULL);

Requires full path.

execlp("ls", "ls", "-l", NULL);

No path needed; searches /bin, /usr/bin, etc.

execle("/bin/ls", "ls", "-l", NULL, my_env_array);

Passes specific environment variables to the new program.

B. The v (Vector) Family: execv, execvp, execvpe

Use these when the number of arguments is dynamic (e.g., when building a Shell).

execv("/bin/ls", args);

execvp("ls", args); (The most commonly used in custom shells).

execvpe("ls", args, my_env_array);

4. Which function to use for what purpose?
Use execvp() if:

Scenario: You are writing a simple Shell or a program that needs to run standard
Linux commands (like ls, grep, gcc).

Why: You don't want to hardcode /bin/ls because on some systems it might be in
/usr/local/bin. The p (Path) handles this for you.

Use execl() if:

Scenario: You are running a specific script or binary that you created yourself
and you know exactly where it is located.

Why: It is more secure because it doesn't rely on the PATH variable, which can
be manipulated by users.

Use execv() if:

Scenario: You have a dynamic array of strings. For example, you are taking user
input from a prompt, splitting it into words, and storing them in an array.

Why: You cannot pass an array to an l (List) function; it requires a v (Vector)
function.

Use execle() or execvpe() if:

Scenario: You are writing a security-sensitive application or a "Container-like"
tool.

Why: You want the new process to have a clean environment or specific variables
(like LD_LIBRARY_PATH) that are different from the parent process.


In all exec functions, the first argument of the program itself (the first index
in the list or array) should usually be the name of the program.

Wrong: execlp("ls", "-l", NULL);

Correct: execlp("ls", "ls", "-l", NULL); (The system expects argv[0] to be theprogram name).

*/