#include <stdio.h>
#include <string.h>

#define GO 1073741824.0
#define MAX_NOMBRE 1000000000000000.0

typedef struct s_unite
{
	const char	*option;
	const char	*nom;
	double		facteur;
}	t_unite;

/* Cherche l'unite d'une option ("-m" -> Mo) ; NULL si l'option est inconnue */
static const t_unite	*trouver_unite(const char *option)
{
	static const t_unite	unites[] = {
	{"-o", "o", 1.0},
	{"-k", "Ko", 1024.0},
	{"-m", "Mo", 1024.0 * 1024.0},
	{"-g", "Go", GO},
	{"-t", "To", GO * 1024.0},
	{NULL, NULL, 0.0}
	};
	int						i;

	i = 0;
	while (unites[i].option != NULL)
	{
		if (strcmp(option, unites[i].option) == 0)
			return (&unites[i]);
		i++;
	}
	return (NULL);
}

/* Lit un nombre sans signe : chiffres avec au plus un '.' ou une ',' */
/* Renvoie 0 si le texte est valide (le nombre est ecrit dans *nombre) */
static int	lire_nombre(const char *s, double *nombre)
{
	double	echelle;
	int		chiffres;

	*nombre = 0.0;
	echelle = 0.0;
	chiffres = 0;
	while (*s != '\0')
	{
		if (*s >= '0' && *s <= '9')
		{
			chiffres++;
			if (echelle == 0.0)
				*nombre = *nombre * 10.0 + (*s - '0');
			else
			{
				*nombre += (*s - '0') / echelle;
				echelle *= 10.0;
			}
		}
		else if ((*s == '.' || *s == ',') && echelle == 0.0)
			echelle = 10.0;
		else
			return (1);
		s++;
	}
	return (chiffres == 0);
}

/* Nombre de decimales a afficher : 3 au minimum, plus si le resultat */
/* est petit, pour toujours voir au moins 3 chiffres significatifs */
static int	decimales(double valeur)
{
	int	dec;

	dec = 3;
	if (valeur == 0.0)
		return (dec);
	while (valeur < 0.1 && dec < 15)
	{
		valeur = valeur * 10.0;
		dec++;
	}
	return (dec);
}

/* Convertit un nombre ; renvoie 0 si tout va bien, 1 en cas d'erreur */
static int	convertir(const char *arg, const t_unite *unite)
{
	double	nombre;
	double	resultat;

	if (lire_nombre(arg, &nombre) != 0)
	{
		if (arg[0] == '-')
			fprintf(stderr, "converto: option inconnue : '%s'\n", arg);
		else
			fprintf(stderr, "converto: valeur invalide : '%s'\n", arg);
		return (1);
	}
	if (nombre >= MAX_NOMBRE)
	{
		fprintf(stderr, "converto: nombre trop grand : '%s' ", arg);
		fprintf(stderr, "(15 chiffres maximum)\n");
		return (1);
	}
	resultat = nombre * unite->facteur / GO;
	printf("%12s %-2s  ->  %.*f Go\n", arg, unite->nom,
		decimales(resultat), resultat);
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
	printf("Nombres : chiffres avec un point ou une virgule (1.5 ou 1,5)\n");
	printf("Exemple : converto 2048 \n	  converto -o 2472858645\n 	  converto -t 1 -m 2048 433017\n");
}

int	main(int argc, char **argv)
{
	int				i;
	int				erreur;
	int				nb;
	const t_unite	*unite;

	if (argc < 2)
	{
		fprintf(stderr, "Aide : converto -h\n");
		return (1);
	}
	i = 1;
	erreur = 0;
	nb = 0;
	unite = trouver_unite("-m");
	while (i < argc)
	{
		if (strcmp(argv[i], "-h") == 0 || strcmp(argv[i], "--help") == 0)
		{
			afficher_aide();
			return (0);
		}
		if (trouver_unite(argv[i]) != NULL)
			unite = trouver_unite(argv[i]);
		else
		{
			nb++;
			if (convertir(argv[i], unite) != 0)
				erreur = 1;
		}
		i++;
	}
	if (nb == 0)
	{
		fprintf(stderr, "converto: aucun nombre a convertir\n");
		return (1);
	}
	return (erreur);
}