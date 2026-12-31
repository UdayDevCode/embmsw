#include "armarchexp.h"

int global_initialized = 100;
int global_uninitialized;

static int file_static = 200;

const int global_constant = 300;

void example(void)
{
    int local = 10;
    static int persistent = 20;

    const int local_constant = 30;

    uint8_t buffer[100] = {0};
    buffer[0] = 50;
}

int calculate(void)
{
    int x = 10;
    int y = 20;
    int z = x + y;

    return z;
}

char *p1;
int *p2;
double *p3;
uint64_t *p4;
void *p5;
int **p6;

uint8_t *p7;
uint16_t *p8;
uint32_t *p9;

int64_t *p10;

int32_t read_signed(const int8_t *p)
{
    return *p;
}

uint32_t read_unsigned(const uint8_t *p)
{
    return *p;
}

void data_producer(void)
{
    uint8_t datau8 = 0xFF;
    int8_t datas8 = 0xFF;

    read_signed(&datas8);
    read_unsigned(&datau8);

}

void test_function(void)
{
    example();
    int calc_ret = calculate();
    data_producer();
}

