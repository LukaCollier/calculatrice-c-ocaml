make :
	gcc -o infixetopostfixe -fsanitize=address -Wall itpv2.c
	ocamlc -o calcul pcaml.ml

clean :
	rm infixetopostfixe
	rm pcaml.cmi
	rm pcaml.cmo
	rm calcul
