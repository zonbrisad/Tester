/**
 *---------------------------------------------------------------------------
 * @brief    Test of c23 features
 *
 * @file     main.c
 * @author   Peter Malmberg <peter.malmberg@gmail.com>
 * @version  0.01
 * @date     2023-11-12
 * @license  MIT
 *
 *---------------------------------------------------------------------------
 *
 *
 */

// Include ------------------------------------------------------------------

#if __has_include (<stdio.h>)
#include <stdio.h>
#endif

#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>
#include <string.h>
#include "main.h"

// Macros -------------------------------------------------------------------

// constexpr char* ces = "Kalle";
constexpr int val_int = 123;
constexpr float val_float = val_int + 0.45f;

// Prototypes ---------------------------------------------------------------

// Datatypes ----------------------------------------------------------------
typedef struct {
	long int ma;
	long int mb;
} test_s;

// Variables ----------------------------------------------------------------

test_s a = {.ma = 1, .mb = 2};
test_s b = {3, 4};

static const char embedded_hello_txt[] = {
    #embed "hello.txt"
};

// Code ---------------------------------------------------------------------

static void print_s(test_s *x) {
	printf("test_s a=%032lb  %06ld, b=%032lb %p\n", x->ma, x->ma, x->mb, x);
}


[[deprecated]]
static void depr(void) {
	printf("Deprecated\n");
}


// void print_size(test_s x[])
// {
// 	printf("Size: %lu\n", sizeof(x));
// }

test_s slist[] = {
		{.ma = 1, .mb = 2},
		{.ma = 3, .mb = 4},
		{.ma = 5, .mb = 6},
		{.ma = 7, .mb = 8},
		{0},
		[10] =
    {.ma = 7, .mb = 8},

};

int func(int l[static 2]) {
	return l[0];
}

void print_array(int *array, size_t size) {
	for (size_t i = 0; i < size; i++) {
		printf("%d ", array[i]);
	}
	printf("\n");
}

int main(void) {
	int x1[] = {1};
	int x2[] = {2, 3};
	int x3[] = {3, 4, 5};
	bool bl = false;
	int x = 0b10101;
	char str[] = "Hello";
	char str2[12];
	auto autostr = "123";
	auto autoint = 456;
	int y = 1'000'000;
    
	printf("Constexpr(int):   %d\n",   val_int);
	printf("Constexpr(float): %.2f\n", val_float);

	depr();  // compile time warning
//	str2 = strdup(str);
  	
	// for (size_t i = 0; i < 10; i++) {
	// 	printf("Row %ld\n", i);
	// }

	func(x1);
	func(x2);
	func(x3);
	func(NULL);

	print_s(&slist[0]);
	print_s(&slist[3]);
	print_s(&slist[4]);
	print_s(&slist[5]);
	print_s(&slist[10]);
	print_s(&slist[100]);

	printf("Size: %ld\n", sizeof(slist));
	printf("C standard: %ld\n", __STDC_VERSION__);

	// Print the embedded string
	printf("Embedded string: %s\n", embedded_hello_txt);
	printf("Embedded string size: %zu\n", sizeof(embedded_hello_txt));

	return 0;
}
