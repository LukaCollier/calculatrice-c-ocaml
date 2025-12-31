Utilisation du programme:
-dans un terminal compiler le programme avec make
-pour effectuer un calcul il faut utiliser la commande ./infixetopostfixe (l'expression à calculer en tre guillemets ) | ./calcul
-une fois terminer utilisé make clean pour supprimer les executables

information utile:
   -la division par 0 renvoie inf




cas interresant du jeu de test:
    '-4+5-4' resultat 1. transformation de l'expression: _-4_5_+4_- attendu 1.
    '5*(2-3+6!)/2' resultat 1797.5 transformation de l'expression: 5_2_3__-_6_!_+__*_2_/ attendu  1797.5
    '278*6.25/2+3720' resultat 4588.75 transformation de l'expression:  278_6.25__*_2__/_3720_+ attendu 4588.75
    '32680+17320-6299/4!+3720' resultat 53457.5416667 transformation de l'expression: 32680_17320__+_6299_4_!__/__-_3720_+ attendu  53457.5416667
    '2005^2+1801+(74/3+28/3!)' resultat 4021855.33333 transformation de l'expression: 2005_2__^_1801__+_74_3__/_28_3_!_/_+_+    attendu 4021855.33333
    '2/(2-2)' attendu inf resultat inf transformation de l'expression 2_2_2_-_/
