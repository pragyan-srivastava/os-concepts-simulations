/*
 * File: 4-multiple-fork.c
 * Author: PS
 * Date: 2026-04-18
 * Description: Demonstrates a complex process tree creation using multiple fork() calls,
 *              with an included visualization of the resulting process hierarchy.
 */

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

int main() {
  int id0 = fork();
  if (id0 == 0) {
    int id1 = fork();
    if (id0 == 0) {
      fork(); // variables are shared with child processes
    }
    if (id1 > 0) {
      fork();
    }
  }
  printf("hello world\n");
}
// p0(main)
//  |-> p1
//  |    |---------->  p2
//  |    |              |-> p3
//  |    |---> p4       |    |
//  |    |      |-> p5  |    |
//  |    |      |   |   |    |
//  |    |-> p6 |   |   |    |
//  |    |    | |   |   |    |

//  Total : 7 Processes - 7 times prints
