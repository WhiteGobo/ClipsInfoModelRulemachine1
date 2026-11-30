(defrule importtest
	=>
	(bind ?data
		"<http://example.com/op>(1 2 3)"
	)
	(<http://white.gobo/ClipsInfoModelRulemachine1#load> ?data "rifps")
)

(defrule test
	(Atom (op <http://example.com/op>)
		(args 1 2 3)
	)
	=>
	(AssertAtom <http://example.com/ok>)
)
