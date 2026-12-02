#include <stdio.h>
#include <ctype.h>

char *s;
int err;

void unexpected(char c)
{
	if (c)
		printf("Unexpected token '%c'\n", c);
	else
		printf("Unexpected end of input\n");
}

int fail(void)
{
	if (!err)
		unexpected(*s);
	err = 1;
	return (0);
}

int sum(void);

int factor(void)
{
	int n;

	if (isdigit(*s))
		return (*s++ - '0');
	if (*s == '(')
	{
		s++;
		n = sum();
		if (*s != ')')
			return (fail());
		s++;
		return (n);
	}
	return (fail());
}

int product(void)
{
	int n;

	n = factor();
	while (*s == '*')
	{
		s++;
		n *= factor();
	}
	return (n);
}

int sum(void)
{
	int n;

	n = product();
	while (*s == '+')
	{
		s++;
		n += product();
	}
	return (n);
}

int main(int ac, char **av)
{
	int n;

	if (ac != 2)
		return (1);
	s = av[1];
	n = sum();
	if (*s)
		fail();
	if (err)
		return (1);
	printf("%d\n", n);
	return (0);
}
