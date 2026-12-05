# ConverTo
Convertisseur en ligne de commande principalement pour Octet, Megaoctets, Gigaoctets ect...  

Usage : converto UNITE NOMBRE ... [-to SORTIE]  
	Convertit des tailles, en Go par defaut. L'unite est obligatoire devant les nombres.

	  -o                  octets  
	  -k  -m  -g  -t      Ko Mo Go To (base 1000)  
	  -ki -mi -gi -ti     Kio Mio Gio Tio (base 1024)  
	  -to SORTIE          unite du resultat, a la fin : o, k, m, g, t, ki, mi, gi ou ti  
	  -h, --help          affiche cette aide (seul)
	  
Exemple : converto -o 265465218968 -to gi

Installation : 

	sudo apt install git build-essential
	git clone https://github.com/Ketadev420/converto.git
	cd converto
	make
	sudo make install
Désinstallation : 

	sudo make uninstall
