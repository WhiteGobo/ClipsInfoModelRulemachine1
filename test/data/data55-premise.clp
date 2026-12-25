(defrule rule1 
	=>
	(println "rule1 rung qwertz")
	(println "test ""
	"(<http://www.w3.org/2007/rif-builtin-function#concat> "foo" "bar")"
	"(<http://www.w3.org/2007/rif-builtin-function#string-join> "foo" "bar" ",")"
	substring "(<http://www.w3.org/2007/rif-builtin-function#substring> "foobar" 3)"
	substring "(<http://www.w3.org/2007/rif-builtin-function#substring> "foobar" 0 3)"
	length "(<http://www.w3.org/2007/rif-builtin-function#string-length> "foo")"
	upper "(<http://www.w3.org/2007/rif-builtin-function#upper-case> "FooBar")"
	lower "(<http://www.w3.org/2007/rif-builtin-function#lower-case> "FooBar")"
	"(gen-literal "RIF%20Basic%20Logic%20Dialect")"
	encode for uri "(<http://www.w3.org/2007/rif-builtin-function#encode-for-uri> "RIF Basic Logic Dialect")"
	iri2uri exp "(gen-literal "http://www.example.com/~b%C3%A9b%C3%A9")"
	iri2uri     "(<http://www.w3.org/2007/rif-builtin-function#iri-to-uri> "http://www.example.com/~bébé")"
	substring before "(<http://www.w3.org/2007/rif-builtin-function#substring-before> "foobar" "bar")"
	substring after "(<http://www.w3.org/2007/rif-builtin-function#substring-after> "foobar" "foo")"
	"(gen-literal "javascript:if (navigator.browserLanguage == 'fr') window.open('http://www.example.com/~b%C3%A9b%C3%A9');")"
	escape for html 
	"(<http://www.w3.org/2007/rif-builtin-function#escape-html-uri> (gen-literal "javascript:if (navigator.browserLanguage == 'fr') window.open('http://www.example.com/~bébé');" ))"
	substring before "(<http://www.w3.org/2007/rif-builtin-function#substring-before> "foobar" "bar")"
	escape4html  in "(gen-literal "javascript:if (navigator.browserLanguage == 'fr') window.open('http://www.example.com/~b%C3%A9b%C3%A9');")"
	escape4html out "(<http://www.w3.org/2007/rif-builtin-function#escape-html-uri> (gen-literal "javascript:if (navigator.browserLanguage == 'fr') window.open('http://www.example.com/~bébé');" ))"
	replace     "(<http://www.w3.org/2007/rif-builtin-function#replace> "abcd" (gen-literal "(ab)|(a)") (gen-literal "[1=$1][2=$2]"))"
"
	)
	(facts)
	(matches rule0)
)

(deffacts facts0
	(Atom (op 1) (args (<http://www.w3.org/2007/rif-builtin-function#compare> "bar" "foo")))
	(Atom (op 2) (args (<http://www.w3.org/2007/rif-builtin-function#compare> "foo" "bar")))
	(Atom (op 3) (args (<http://www.w3.org/2007/rif-builtin-function#compare> "bar" "bar")))
	(Atom (op 4) (args (<http://www.w3.org/2007/rif-builtin-function#concat> "foo" "bar")))
	(Atom (op 5) (args (<http://www.w3.org/2007/rif-builtin-function#concat> "foo" "bar" "foo")))
	(Atom (op 6) (args (<http://www.w3.org/2007/rif-builtin-function#string-join> "foo" "bar" ",")))
	(Atom (op 7) (args (<http://www.w3.org/2007/rif-builtin-function#substring> "foobar" 3)))
	(Atom (op 8) (args (<http://www.w3.org/2007/rif-builtin-function#substring> "foobar" 0 3)))
	(Atom (op 9) (args (<http://www.w3.org/2007/rif-builtin-function#string-length> "foo")))
	(Atom (op 10) (args (<http://www.w3.org/2007/rif-builtin-function#upper-case> "FooBar")))
	(Atom (op 11) (args (<http://www.w3.org/2007/rif-builtin-function#lower-case> "FooBar")))
	(Atom (op 12) (args (<http://www.w3.org/2007/rif-builtin-function#encode-for-uri> "RIF Basic Logic Dialect")))
	(Atom (op 13) (args (<http://www.w3.org/2007/rif-builtin-function#iri-to-uri> "http://www.example.com/~bébé")))
	(Atom (op 14) (args
		(<http://www.w3.org/2007/rif-builtin-function#escape-html-uri> (gen-literal "javascript:if (navigator.browserLanguage == 'fr') window.open('http://www.example.com/~bébé');" ))
		(gen-literal "javascript:if (navigator.browserLanguage == 'fr') window.open('http://www.example.com/~b%C3%A9b%C3%A9');")
	))
	(Atom (op 15) (args (<http://www.w3.org/2007/rif-builtin-function#substring-before> "foobar" "bar")))
	(Atom (op 16) (args
		(<http://www.w3.org/2007/rif-builtin-function#substring-after> "foobar" "foo")))
	(Atom (op 17) (args
		(<http://www.w3.org/2007/rif-builtin-function#replace> "abcd" (gen-literal "(ab)|(a)") (gen-literal "[1=$1][2=$2]"))))
	(Atom (op 18) (args (<http://www.w3.org/2007/rif-builtin-predicate#contains> "foobar" "foo")))
	(Atom (op 19) (args (<http://www.w3.org/2007/rif-builtin-predicate#starts-with> "foobar" "foo")))
	(Atom (op 20) (args (<http://www.w3.org/2007/rif-builtin-predicate#ends-with> "foobar" "bar")))
	(Atom (op 21) (args
		(<http://www.w3.org/2007/rif-builtin-predicate#matches> "abracadabra" (gen-literal "\\u005Ea.*a$"))
		;(<http://www.w3.org/2007/rif-builtin-predicate#matches> "abracadabra" (gen-literal "^a.*a$"))
	))
	(Atom (op 22) (args
		(<http://www.w3.org/2007/rif-builtin-predicate#is-literal-anyURI>
			(gen-literal
				"http://www.example.org"
				"http://www.w3.org/2001/XMLSchema#anyURI"))
	))
)


(defrule rule0
	(Atom (op 1) (args -1))
	;(test (eq -1 (<http://www.w3.org/2007/rif-builtin-function#compare> "bar" "foo")))
	(Atom (op 2) (args 1))
	;(test (eq 1 (<http://www.w3.org/2007/rif-builtin-function#compare> "foo" "bar")))
	(Atom (op 3) (args 0))
	;(test (eq 0 (<http://www.w3.org/2007/rif-builtin-function#compare> "bar" "bar")))

	(Atom (op 4) (args =(gen-literal "foobar")))
	;(test (eq (gen-literal "foobar") (<http://www.w3.org/2007/rif-builtin-function#concat> "foo" "bar")))
	(Atom (op 5) (args =(gen-literal "foobarfoo")))
	;(test (eq (gen-literal "foobarfoo") (<http://www.w3.org/2007/rif-builtin-function#concat> "foo" "bar" "foo")))
	(Atom (op 6) (args =(gen-literal "foo,bar")))
	;(test (eq (gen-literal "foo,bar") (<http://www.w3.org/2007/rif-builtin-function#string-join> "foo" "bar" ",")))
	(Atom (op 7) (args =(gen-literal "bar")))
	;(test (eq (gen-literal "bar") (<http://www.w3.org/2007/rif-builtin-function#substring> "foobar" 3)))
	(Atom (op 8) (args =(gen-literal "fo")))
	;(test (eq (gen-literal "fo") (<http://www.w3.org/2007/rif-builtin-function#substring> "foobar" 0 3)))
	(Atom (op 9) (args 3))
	;(test (eq 3 (<http://www.w3.org/2007/rif-builtin-function#string-length> "foo")))
	(Atom (op 10) (args "FOOBAR"))
	;(test (eq "FOOBAR" (<http://www.w3.org/2007/rif-builtin-function#upper-case> "FooBar")))
	(Atom (op 11) (args "foobar"))
	;(test (eq "foobar" (<http://www.w3.org/2007/rif-builtin-function#lower-case> "FooBar")))
	(Atom (op 12) (args =(gen-literal "RIF%20Basic%20Logic%20Dialect")))
	;(test (eq
	;	(gen-literal "RIF%20Basic%20Logic%20Dialect")
	;	(<http://www.w3.org/2007/rif-builtin-function#encode-for-uri> "RIF Basic Logic Dialect")
	;))
	(Atom (op 13) (args =(gen-literal "http://www.example.com/~b%C3%A9b%C3%A9")))
	;(test (eq
	;	(gen-literal "http://www.example.com/~b%C3%A9b%C3%A9")
	;	(<http://www.w3.org/2007/rif-builtin-function#iri-to-uri> "http://www.example.com/~bébé")
	;))
	(Atom (op 14) (args ?x14 ?x14))
     	;(test (eq
	;	(gen-literal "javascript:if (navigator.browserLanguage == 'fr') window.open('http://www.example.com/~b%C3%A9b%C3%A9');")
	;	(<http://www.w3.org/2007/rif-builtin-function#escape-html-uri> (gen-literal "javascript:if (navigator.browserLanguage == 'fr') window.open('http://www.example.com/~bébé');" ))
	;))
	(Atom (op 15) (args "foo"))
     	;(test (eq "foo"
	;	(<http://www.w3.org/2007/rif-builtin-function#substring-before> "foobar" "bar")
	;))
	(Atom (op 16) (args "bar"))
     	;(test (eq "bar"
	;	(<http://www.w3.org/2007/rif-builtin-function#substring-after> "foobar" "foo")
	;))
	(Atom (op 17) (args "[1=ab][2=]cd"))
     	;(test (eq (gen-literal "[1=ab][2=]cd")
	;	(<http://www.w3.org/2007/rif-builtin-function#replace> "abcd" (gen-literal "(ab)|(a)") (gen-literal "[1=$1][2=$2]"))
	;))
	(Atom (op 18) (args TRUE))
	;(test (<http://www.w3.org/2007/rif-builtin-predicate#contains> "foobar" "foo"))
	(Atom (op 19) (args TRUE))
	;(test (<http://www.w3.org/2007/rif-builtin-predicate#starts-with> "foobar" "foo"))
	(Atom (op 20) (args TRUE))
	;(test (<http://www.w3.org/2007/rif-builtin-predicate#ends-with> "foobar" "bar"))
	(Atom (op 21) (args TRUE $?))
	;(test (<http://www.w3.org/2007/rif-builtin-predicate#matches> "abracadabra" (gen-literal "^a.*a$")))
	(Atom (op 22) (args TRUE))
     	;(test (<http://www.w3.org/2007/rif-builtin-predicate#is-literal-anyURI>
	;	(gen-literal "http://www.example.org" "http://www.w3.org/2001/XMLSchema#anyURI" ) ))
	;(Atom (op 23) (args TRUE))
	(test (<http://www.w3.org/2007/rif-builtin-predicate#is-literal-not-anyURI> 1 ))
	;(Atom (op 24) (args TRUE))
	(test (<http://www.w3.org/2007/rif-builtin-predicate#is-literal-anyURI>
		(<http://www.w3.org/2001/XMLSchema#anyURI> "http://www.example.org"  )))

	=>
	(<http://white.gobo/ClipsInfoModelRulemachine1#import> "http://example.com/data-ok-import")
)
