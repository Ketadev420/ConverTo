#include <stdio.h>
#include <string.h>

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
	{"-k", "Ko", 1000.0},
	{"-m", "Mo", 1000000.0},
	{"-g", "Go", 1000000000.0},
	{"-t", "To", 1000000000000.0},
	{"-ki", "Kio", 1024.0},
	{"-mi", "Mio", 1048576.0},
	{"-gi", "Gio", 1073741824.0},
	{"-ti", "Tio", 1099511627776.0},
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

/* Unite de sortie sans tiret ("m" ou "mi") ; NULL si inconnue */
static const t_unite	*unite_sortie(const char *nom)
{
	char	option[4];

	if (strlen(nom) < 1 || strlen(nom) > 2)
		return (NULL);
	option[0] = '-';
	strcpy(option + 1, nom);
	return (trouver_unite(option));
}

/* "-to UNITE" : accepte seulement a la fin de la commande */
/* *fin recule pour que main ne relise pas "-to UNITE" */
/* Renvoie 0 si tout va bien, 1 en cas d'erreur */
static int	lire_sortie(char **argv, int *fin, const t_unite **sortie)
{
	int	i;

	i = 1;
	while (i < *fin && strcmp(argv[i], "-to") != 0)
		i++;
	if (i == *fin)
		return (0);
	if (i != *fin - 2)
	{
		fprintf(stderr, "converto: -to s'ecrit a la fin : -to UNITE\n");
		return (1);
	}
	*sortie = unite_sortie(argv[i + 1]);
	if (*sortie == NULL)
	{
		fprintf(stderr, "converto: unite de sortie inconnue : '%s' ",
			argv[i + 1]);
		fprintf(stderr, "(o, k, m, g, t, ki, mi, gi ou ti)\n");
		return (1);
	}
	*fin = i;
	return (0);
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
static int	convertir(const char *arg, const t_unite *entree,
		const t_unite *sortie)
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
	resultat = nombre * entree->facteur / sortie->facteur;
	printf("%12s %-3s  ->  %.*f %s\n", arg, entree->nom,
		decimales(resultat), resultat, sortie->nom);
	return (0);
}

/* Affiche le mode d'emploi */
static void	afficher_aide(void)
{
	printf("Usage : converto UNITE NOMBRE ... [-to SORTIE]\n");
	printf("Convertit des tailles, en Go par defaut.\n\n");
	printf("UNITE (obligatoire) des nombres qui suivent :\n");
	printf("  -o                  octets\n");
	printf("  -k  -m  -g  -t      Ko Mo Go To (base 1000)\n");
	printf("  -ki -mi -gi -ti     Kio Mio Gio Tio (base 1024)\n\n");
	printf("  -to SORTIE   unite du resultat, a la fin :\n");
	printf("               o, k, m, g, t, ki, mi, gi ou ti\n");
	printf("  -h, --help   affiche cette aide\n\n");
	printf("Nombres : chiffres avec un point ou une virgule (1.5 ou 1,5)\n");
	printf("Exemple : converto -o 265465218968 -to gi\n");
}

int	main(int argc, char **argv)
{
	int				i;
	int				fin;
	int				erreur;
	int				nb;
	const t_unite	*unite;
	const t_unite	*sortie;

	if (argc < 2)
	{
		fprintf(stderr, "Aide : converto -h\n");
		return (1);
	}
	fin = argc;
	sortie = trouver_unite("-g");
	if (lire_sortie(argv, &fin, &sortie) != 0)
		return (1);
	i = 1;
	erreur = 0;
	nb = 0;
	unite = NULL;
	while (i < fin)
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
			if (unite == NULL && argv[i][0] != '-')
			{
				fprintf(stderr, "converto: unite manquante avant '%s' ",
					argv[i]);
				fprintf(stderr, "(aide : converto -h)\n");
				return (1);
			}
			nb++;
			if (convertir(argv[i], unite, sortie) != 0)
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