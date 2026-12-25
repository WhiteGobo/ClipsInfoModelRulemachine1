(defrule rule1 
	=>
	(println "rule1 rung qwertz")
	(println "test "(gen-literal "Hello World!"))
	(println "test Hello%20World!^^http://example.com/customdatatype == "(gen-literal "Hello World!" "http://example.com/customdatatype"))
	(println "test "(gen-string-lang "Hello World!"))
	(println "test "(gen-string-lang "Hello World!" "en"))

	(println "test "(gen-literal "1" "http://www.w3.org/2001/XMLSchema#decimal"))
	(println "test "(gen-literal "1" "http://www.w3.org/2001/XMLSchema#integer"))
	(println "test "(gen-literal "1" "http://www.w3.org/2001/XMLSchema#boolean"))
	(facts)
	(matches rule0)
)
(deffacts fact0
	(Atom (op 1) (args (gen-literal "Hello World!")))
	(Atom (op 2) (args (gen-literal "Hello World!" "http://www.w3.org/2001/XMLSchema#string")))
	(Atom (op 5) (args
		(gen-literal "Hello World!\\u0040en" "http://www.w3.org/1999/02/22-rdf-syntax-ns#PlainLiteral")))
	(Atom (op 10) (args "\\'clips n3 needs double escaping\\'" (gen-literal "'clips n3 needs double escaping'")))
)

(defrule rule0
	(Atom (op 1) (args "Hello World!"))
	(Atom (op 2) (args "Hello World!"))
	(test (eq "Hello World!^^http://example.com/customdatatype" (gen-literal "Hello World!" "http://example.com/customdatatype")))
	(test (eq "Hello World!@@" (gen-string-lang "Hello World!")))
	(test (eq "Hello World!@@en" (gen-string-lang "Hello World!" "en")))
	(Atom (op 5) (args "Hello World!@@en"))
	(test (eq 1 (gen-literal "1" "http://www.w3.org/2001/XMLSchema#decimal")))
	(test (eq 1 (gen-literal "1" "http://www.w3.org/2001/XMLSchema#integer")))

	(test (eq TRUE (gen-literal "1" "http://www.w3.org/2001/XMLSchema#boolean")))
	(test (eq FALSE (gen-literal "0" "http://www.w3.org/2001/XMLSchema#boolean")))
	(Atom (op 10) (args ?x10 ?x10))
	=>
	(<http://white.gobo/ClipsInfoModelRulemachine1#import> "http://example.com/data-ok-import")
)
