(defrule rule0
	=>
	(<http://white.gobo/ClipsInfoModelRulemachine1#register-prefix>
		"rif" "http://www.w3.org/2007/rif#")
	(<http://white.gobo/ClipsInfoModelRulemachine1#register-prefix>
		"rdf" "http://www.w3.org/1999/02/22-rdf-syntax-ns#")
	(<http://white.gobo/ClipsInfoModelRulemachine1#register-prefix>
		"xs" "http://www.w3.org/2001/XMLSchema#")
	(<http://white.gobo/ClipsInfoModelRulemachine1#import> "http://example.com/data16-import.ttl")
	(facts)
)

(defrule rule1
	(Atom (args "special%20value%5Cnnextline"))
	=>
	(AssertAtom <http://example.com/ok>)
)
