(defrule rule0 =>
	(<http://white.gobo/ClipsInfoModelRulemachine1#import> "http://example.com/data98-import" <http://www.w3.org/ns/entailment/RDF>)
)

(defrule rule1
	(Frame (slotkey <http://example.com/prop>))
	=>
	(AssertAtom <http://example.com/ok>)
)
