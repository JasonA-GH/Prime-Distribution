#include <stdio.h>
#include <math.h>
#include <pthread.h>
#include <stdlib.h>

#define THREADS 2
#define DIST 100000

#include "is_prime.h"

typedef struct
{
  long long dist;
  long long start;
  long long end;
  long long index;
  FILE* f;
}data;

void* checker(void* arg)
{
  data* d = arg;
  
  long long count = 0;
  long long dist = d->dist;
  long long index = d->index*100;
  FILE* f = d->f;

  printf("[%llu]CHECKING: START: %llu END: %llu DIST: %llu\n", d->index, d->start, d->end, d->dist);

  for(long long i=d->start; i < d->end; i++)
    {
      int p = is_prime(i);
      if(p == 1)
	{
	  count++;
	}

      if(i % dist == 0)
	{
	  fprintf(f, "%llu %llu\n", count, i);
	  fflush(f);
	  count = 0;
	}
    }

  fprintf(f, "%llu %llu\n", count, d->end);
  fflush(f);

  
  fprintf(stderr, "[%llu] has completed.\n", d->index);
  fflush(stderr);
  return NULL;
}

void init_data(data* d, long long dis, long long s, long long e, long long i, FILE* f)
{
  d->dist = dis;
  d->start = s;
  d->end = e;
  d->index = i;
  d->f = f;
}

int main(int argc, char* argv[])
{

  if(argc < 2)
    {
      fprintf(stderr, "Incorrect argument count. [file_to_write_prime_count] [starting_number (default: 1)]\n");
      return 1;
    }

  unsigned long long sn = 1;
  if(argc >= 3)
    {
      sn = atoll(argv[2]);
    }

  init_prime_list();
  
  FILE* fz = fopen(argv[1], "w");
  
  unsigned long long start_num = sn;

  data* ds = malloc(sizeof(data)*THREADS);

  pthread_t threads[THREADS];

  init_data(&(ds[0]), DIST/100, 2, DIST, 0, fz);
  pthread_create(&(threads[0]), NULL, checker, &(ds[0]));
  for(int i=1; i < THREADS; i++)
    {

      init_data(&(ds[i]), DIST/100, start_num*DIST*(i+1)+1, start_num*DIST*(i+2), i, fz);
      
      pthread_create(&(threads[i]), NULL, checker, &(ds[i]));
    }
  
  for(int i=0; i < THREADS; i++)
    {
      pthread_join(threads[i], NULL);
    }

  return 0;
}
