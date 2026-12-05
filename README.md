# ConverTo
Convertisseur en ligne de commande principalement pour Octet, Megaoctets, Gigaoctets ect...  

Usage : converto [-o|-k|-m|-g|-t] NOMBRE ...  
	Convertit des tailles en Go (1 Go = 1024 Mo).

	  -o   les nombres suivants sont en octets  
	  -k   en Ko  
	  -m   en Mo (par defaut)  
	  -g   en Go  
	  -t   en To  
	  -h, --help   affiche cette aide
	  
Exemple : converto 2048 -o 2472858645 -t 1

Installation : 

	sudo apt install git build-essential
	git clone https://github.com/Ketadev420/converto.git
	cd converto
	make
	sudo make install
Désinstallation : 

	sudo make uninstall converto
