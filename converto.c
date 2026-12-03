#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Combien d'octets vaut l'option (-1 = ce n'est pas une option d'unite) */
static double	facteur(const char *option)
{
	if (strcmp(option, "-o") == 0)
		return (1.0);
	if (strcmp(option, "-k") == 0)
		return (1024.0);
	if (strcmp(option, "-m") == 0)
		return (1024.0 * 1024.0);
	if (strcmp(option, "-g") == 0)
		return (1024.0 * 1024.0 * 1024.0);
	if (strcmp(option, "-t") == 0)
		return (1024.0 * 1024.0 * 1024.0 * 1024.0);
	return (-1.0);
}

/* Convertit un nombre ; renvoie 0 si tout va bien, 1 en cas d'erreur */
static int	convertir(const char *arg, double mult)
{
	char	*fin;
	double	nombre;

	nombre = strtod(arg, &fin);
	if (fin == arg || *fin != '\0' || !isfinite(nombre) || nombre < 0)
	{
		fprintf(stderr, "converto: valeur invalide : '%s'\n", arg);
		return (1);
	}
	printf("%12s  ->  %.3f Go\n", arg,
		nombre * mult / (1024.0 * 1024.0 * 1024.0));
	return (0);
}

/* Affiche le mode d'emploi */
static void	afficher_aide(void)
{
	printf("Usage : converto [-o|-k|-m|-g|-t] NOMBRE ...\n");
	printf("Convertit des tailles en Go (1 Go = 1024 Mo).\n\n");
	printf("  -o   les nombres suivants sont en octets\n");
	printf("  -k   en Ko\n");
	printf("  -m   en Mo (par defaut)\n");
	printf("  -g   en Go\n");
	printf("  -t   en To\n");
	printf("  -h, --help   affiche cette aide\n\n");
	printf("Exemple : converto 2048 \n	  converto -o 2472858645\n 	  converto -t 1 -m 2048 433017\n");
}

int	main(int argc, char **argv)
{
	int		i;
	int		erreur;
	double	mult;

	if (argc < 2)
	{
		fprintf(stderr, "Aide : converto -h\n");
		return (1);
	}
	if (strcmp(argv[1], "-h") == 0 || strcmp(argv[1], "--help") == 0)
	{
		afficher_aide();
		return (0);
	}
	i = 1;
	erreur = 0;
	mult = 1024.0 * 1024.0;
	while (i < argc)
	{
		if (facteur(argv[i]) > 0)
			mult = facteur(argv[i]);
		else if (convertir(argv[i], mult) != 0)
			erreur = 1;
		i++;
	}
	return (erreur);
}
