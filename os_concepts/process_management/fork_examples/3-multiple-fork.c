/*
 * File: 3-multiple-fork.c
 * Author: PS
 * Date: 2026-03-22
 * Description: Demonstrates a selective fork() where a child process
 *              further forks, creating a multi-level process hierarchy.
 */

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

int main() {
  int id0 = fork();
      if (id0 == 0) {
      fork(); // for selective fork instead always producing 2x childs
    }
  printf("hello world\n");
}
