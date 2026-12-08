(defrule rule0 =>
	(bind ?x (<http://white.gobo/ClipsInfoModelRulemachine1#import> "http://example.com/data99-broken-file.rifps"))
	(if (neq TRUE ?x)
	then
		(println "Import of broken file returned: "?x)
		(AssertAtom <http://example.com/ok>)
	else
		(println "File is broken so this should never trigger")
	)

)
