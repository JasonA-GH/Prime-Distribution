unsigned long long* prime_numbers;
unsigned long long p_index = 0;
//unsigned long long max_count = 17275206;

void init_prime_list()
{

  FILE* prime_file = fopen("primes", "r");
  unsigned long long lines = 0;
  char ch;
  while(!feof(prime_file))
    {
      ch = fgetc(prime_file);
      if(ch == '\n')
	{
	  lines++;
	}
    }

  rewind(prime_file);

  printf("Found %llu prime numbers\n", lines);

  prime_numbers = malloc(sizeof(unsigned long long)*lines*12);
  
  char buffer[256] = {0};//For those big numbers

  while(fgets(buffer, sizeof(buffer), prime_file))
    {
      prime_numbers[p_index] = atoll(buffer);

      p_index++;
    }
  
  fclose(prime_file);
}

int is_prime(unsigned long long p)
{
  if(p == 2 || p == 3) return 1;

  if(p % 2 == 0 || p < 2) return 0;
  //if(p & 1 != 0)
  //return 0;

  unsigned long long num = lround(ceil(sqrt(p)));
  
  for(unsigned long long l=0; (prime_numbers[l] < num); l++)
    {
      if(p % prime_numbers[l] == 0)
	return 0;
    }
  
  return 1;
}
