(defrule rule0
	=>
	(<http://www.w3.org/2007/rif-builtin-action#print> "start rule0")
	(<http://white.gobo/ClipsInfoModelRulemachine1#import> "http://example.com/data83-conclusion.rifps")
	(<http://www.w3.org/2007/rif-builtin-action#print> "step1")
	(bind ?data (<http://white.gobo/ClipsInfoModelRulemachine1#export-rdf> "ttl"))
	(<http://www.w3.org/2007/rif-builtin-action#print> "CIMR1:export-rdf produced: " ?data)
	(reset)
	(<http://www.w3.org/2007/rif-builtin-action#print> "step3")
	(<http://white.gobo/ClipsInfoModelRulemachine1#load> ?data "ttl" "http://www.w3.org/ns/entailment/RDF")
	(<http://www.w3.org/2007/rif-builtin-action#print> "step4")
	(facts)
	(halt)
)
