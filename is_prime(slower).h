unsigned long long* prime_numbers;
unsigned long long p_index = 0;
unsigned long long max_count = 17275206;

void init_prime_list()
{
  //IGNORED
}

int is_prime(unsigned long long p)
{
  if(p == 2 || p == 3) return 1;

  if(p % 2 == 0 || p < 2) return 0;

  unsigned long long num = lround(ceil(sqrt(p)));

  for(unsigned long long l=3; l < num; l+=2)
    {
      if(p % l == 0)
	return 0;
    }
  
 
  return 1;
}
