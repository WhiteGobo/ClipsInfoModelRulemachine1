(defrule rule0
	=>
	(<http://white.gobo/ClipsInfoModelRulemachine1#register-prefix>
		"rif" "http://www.w3.org/2007/rif#")
	(<http://white.gobo/ClipsInfoModelRulemachine1#import> "http://example.com/data-ok-import")
	(bind ?data (<http://white.gobo/ClipsInfoModelRulemachine1#export-rif> "ttl"))
	(<http://www.w3.org/2007/rif-builtin-action#print>
		"CIMR1:export-rif produced: " ?data"%0A")
	(reset)
	(<http://white.gobo/ClipsInfoModelRulemachine1#load> ?data "ttl")
	(facts)
	(halt)
)
