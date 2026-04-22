/*
 * File: 2-multiple-fork.c
 * Author: PS
 * Date: 2026-03-20
 * Description: Demonstrates the effect of multiple fork() calls within a program,
 *              illustrating process duplication and the creation of a process tree.
 */

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h> //Linux specific Library

int main() {
  int n = 0;

  fork();
  n++;
  int id = fork();
  if (id == 0) {
    n++;
  }
  printf("%d\n", n);
  fork();
  printf("==>%d\n", n);
  return 0;
}