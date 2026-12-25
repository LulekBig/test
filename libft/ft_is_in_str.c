int	ft_is_in_str(char c, char *list)
{
	int	i;

	i = 0;
	while (list[i])
	{
		if (list[i] == c)
			return (1);
		i++;
	}
	return (0);
}
