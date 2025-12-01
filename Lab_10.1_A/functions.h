#pragma once
#include "student.h"
#include <string>

int VisibleLength(const string& s);
void Create(Student* s, const int N);
void Print(Student* s, const int N);
int CountLowerThan4(Student* s, const int N);
int FindWorstSubject(Student* s, const int N);