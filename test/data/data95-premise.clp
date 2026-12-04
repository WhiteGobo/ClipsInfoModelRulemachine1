(defrule importtest
	=>
	(printout stderr "testrun for data95
")
	(<http://white.gobo/ClipsInfoModelRulemachine1#load>
		"Document(Prefix(ex <http://example.org/example#>))" "rifps"
	)
	(<http://white.gobo/ClipsInfoModelRulemachine1#load>
		"ex:op(1 2 3)" "rifps"
	)
)

(defrule test
	(Atom (op <http://example.org/example#op>)
		(args 1 2 3)
	)
	=>
	(AssertAtom <http://example.com/ok>)
)
