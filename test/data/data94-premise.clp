(defrule importtest
	=>
	(<http://white.gobo/ClipsInfoModelRulemachine1#register_prefix>
		"ex" "http://example.com/")
	(bind ?data
		"ex:op(1 2 3)"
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
