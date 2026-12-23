is_prime uses the Sieve of Eratosthenes algorithm to find primes but of course you need the primes first. The is_prime(slower) uses the tried and true method of "trial division" to guarantee the number is or isn't prime at the cost of speed, but _will_ get you the primes to allow you to use the Sieve of Eratosthenes.

get_count gets the counts of primes for every DIST/100 distance. E.g. Dist of 1000 gives you the count of primes between 2-10, 10-20, 20-30, ... 980-990, 990-1000

get_primes well, gives you the raw prime numbers up to DIST.

sort.sh uses "sort" to sort the numbers in ascending order, A) because that's nicer to look at and B) because the Sieve of Eratosthenes reads the file line by line.

THREAD in get_primes and get_count is set to 2 so it works, but you can change it to your max thread count and it will work. Just know, that each thread is given a DIST so if you set DIST to 1000 and have 32 threads, the code will generate primes up to 32000.
