(defrule rule0 =>
	(<http://white.gobo/ClipsInfoModelRulemachine1#import> "http://example.com/data97-import" <http://www.w3.org/ns/entailment/RDF>)
)

(defrule rule1
	(Frame (object <http://example.com/A>))
	=>
	(AssertAtom <http://example.com/ok>)
)
