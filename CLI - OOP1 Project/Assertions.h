#pragma once
/*
	If input ends with '|' symbol, it's an error.

	kad je tr dato npr:
	tr "aaa" "bbb"     ili     tr "aaa" "bbb" >(>)c.txt  
	onda  mi je argument-"aaa"  what-"bbb" a with izostavljen
	(nije mi what-"aaa"  with-"bbb" a argument izostavljen i treba sa konzole da se ucita)

	TODO:
	
	batch a.txt >>b.txt

	a.txt:
	a
	echo "F" >>b.txt
	^Z

	onda ce da u  b.txt "a is not recognized as an internal or external command." 
	da bude posle "F" umesto pre

	>> u pipewriteru
	>> vs > u filewriteru


	Q:
	1. Da li redirekcija >> na fajl koji ne postoji baca gresku ili pravi nov fajl?





*/