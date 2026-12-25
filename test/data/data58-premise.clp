(defrule setprefixes 
	=>
	(<http://white.gobo/ClipsInfoModelRulemachine1#register-prefix>
		"rif" "http://www.w3.org/2007/rif#")
	(<http://white.gobo/ClipsInfoModelRulemachine1#register-prefix>
		"rdf" "http://www.w3.org/1999/02/22-rdf-syntax-ns#")
	(<http://white.gobo/ClipsInfoModelRulemachine1#register-prefix>
		"xs" "http://www.w3.org/2001/XMLSchema#")
)


(deffacts facts0
    	(Atom (op 1) (args
		( <http://www.w3.org/2007/rif-builtin-predicate#is-literal-double>  (gen-literal "1.2E34" "http://www.w3.org/2001/XMLSchema#double" ) )))
    	(Atom (op 2) (args
    		( <http://www.w3.org/2007/rif-builtin-predicate#is-literal-float>  (gen-literal "-INF" "http://www.w3.org/2001/XMLSchema#float" ) )))
    	(Atom (op 3) (args
    		( <http://www.w3.org/2007/rif-builtin-predicate#is-literal-decimal>  1 )))
    	(Atom (op 4) (args
    		( <http://www.w3.org/2007/rif-builtin-predicate#is-literal-integer>  1 )))
    	(Atom (op 5) (args
    		( <http://www.w3.org/2007/rif-builtin-predicate#is-literal-long>  1 )))
    	(Atom (op 6) (args
    		( <http://www.w3.org/2007/rif-builtin-predicate#is-literal-int>  1 )))
    	(Atom (op 7) (args
    		( <http://www.w3.org/2007/rif-builtin-predicate#is-literal-short>  1 )))
    	(Atom (op 8) (args
    		( <http://www.w3.org/2007/rif-builtin-predicate#is-literal-byte>  1 )))
    	(Atom (op 9) (args
    		( <http://www.w3.org/2007/rif-builtin-predicate#is-literal-nonNegativeInteger>  1 ) ))
    	(Atom (op 10) (args
    		( <http://www.w3.org/2007/rif-builtin-predicate#is-literal-positiveInteger>  1 ) ))
    	(Atom (op 11) (args
    		( <http://www.w3.org/2007/rif-builtin-predicate#is-literal-unsignedLong>  1 ) ))
    	(Atom (op 12) (args
    		( <http://www.w3.org/2007/rif-builtin-predicate#is-literal-unsignedInt>  1 ) ))
    	(Atom (op 13) (args
    		( <http://www.w3.org/2007/rif-builtin-predicate#is-literal-unsignedShort>  1 ) ))
    	(Atom (op 14) (args
    		( <http://www.w3.org/2007/rif-builtin-predicate#is-literal-unsignedByte>  1 )))
    	(Atom (op 15) (args
    		( <http://www.w3.org/2007/rif-builtin-predicate#is-literal-nonPositiveInteger>  -1 ) ))
    	(Atom (op 16) (args
    		( <http://www.w3.org/2007/rif-builtin-predicate#is-literal-negativeInteger>  -1 ) ))
    	(Atom (op 17) (args
    		( <http://www.w3.org/2007/rif-builtin-predicate#is-literal-not-double>  "foo" ) ))
    	(Atom (op 18) (args
    		( <http://www.w3.org/2007/rif-builtin-predicate#is-literal-not-float>  "foo" ) ))
    	(Atom (op 19) (args
    		( <http://www.w3.org/2007/rif-builtin-predicate#is-literal-not-hexBinary>  "foo" ) ))
    	(Atom (op 20) (args
    		( <http://www.w3.org/2007/rif-builtin-predicate#is-literal-not-decimal>  "foo" ) ))
    	(Atom (op 21) (args
    		( <http://www.w3.org/2007/rif-builtin-predicate#is-literal-not-integer>  "foo" ) ))
    	(Atom (op 22) (args
    		( <http://www.w3.org/2007/rif-builtin-predicate#is-literal-not-long>  "foo" ) ))
    	(Atom (op 23) (args
    		( <http://www.w3.org/2007/rif-builtin-predicate#is-literal-not-int>  "foo" ) ))
    	(Atom (op 24) (args
    		( <http://www.w3.org/2007/rif-builtin-predicate#is-literal-not-short>  "foo" ) ))
    	(Atom (op 25) (args
    		( <http://www.w3.org/2007/rif-builtin-predicate#is-literal-not-byte>  "foo" ) ))
    	(Atom (op 26) (args
    		( <http://www.w3.org/2007/rif-builtin-predicate#is-literal-not-nonNegativeInteger>  "foo" ) ))
    	(Atom (op 27) (args
    		( <http://www.w3.org/2007/rif-builtin-predicate#is-literal-not-positiveInteger>  "foo" ) ))
    	(Atom (op 28) (args
    		( <http://www.w3.org/2007/rif-builtin-predicate#is-literal-not-unsignedLong>  "foo" ) ))
    	(Atom (op 29) (args
    		( <http://www.w3.org/2007/rif-builtin-predicate#is-literal-not-unsignedInt>  "foo" ) ))
    	(Atom (op 30) (args
    		( <http://www.w3.org/2007/rif-builtin-predicate#is-literal-not-unsignedShort>  "foo" ) ))
    	(Atom (op 31) (args
    		( <http://www.w3.org/2007/rif-builtin-predicate#is-literal-not-unsignedByte>  "foo" ) ))
    	(Atom (op 32) (args
    		( <http://www.w3.org/2007/rif-builtin-predicate#is-literal-not-nonPositiveInteger>  "foo" ) ))
    	(Atom (op 33) (args
    		( <http://www.w3.org/2007/rif-builtin-predicate#is-literal-not-negativeInteger>  "foo" ) ))
    	(Atom (op 34) (args
    		( <http://www.w3.org/2007/rif-builtin-predicate#is-literal-double> ( <http://www.w3.org/2001/XMLSchema#double> "1.2E34" ) ) ))
    	(Atom (op 35) (args
    		( <http://www.w3.org/2007/rif-builtin-predicate#is-literal-float> ( <http://www.w3.org/2001/XMLSchema#float> "-1" ) ) ))
    	(Atom (op 36) (args
    		( <http://www.w3.org/2007/rif-builtin-predicate#is-literal-hexBinary> ( <http://www.w3.org/2001/XMLSchema#hexBinary>   "aabb" ) ) ))
    	(Atom (op 37) (args
    		( <http://www.w3.org/2007/rif-builtin-predicate#is-literal-decimal> ( <http://www.w3.org/2001/XMLSchema#decimal>  "1" ) ) ))
    	(Atom (op 38) (args
    		( <http://www.w3.org/2007/rif-builtin-predicate#is-literal-integer> (  <http://www.w3.org/2001/XMLSchema#integer> "1" ) ) ))
    	(Atom (op 39) (args
    		( <http://www.w3.org/2007/rif-builtin-predicate#is-literal-long> ( <http://www.w3.org/2001/XMLSchema#long> "1" ) ) ))
    	(Atom (op 40) (args
    		( <http://www.w3.org/2007/rif-builtin-predicate#is-literal-int> (  <http://www.w3.org/2001/XMLSchema#int> "1" ) ) ))
    	(Atom (op 41) (args
    		( <http://www.w3.org/2007/rif-builtin-predicate#is-literal-short> (  <http://www.w3.org/2001/XMLSchema#short> "1" ) ) ))
    	(Atom (op 42) (args
    		( <http://www.w3.org/2007/rif-builtin-predicate#is-literal-byte> (  <http://www.w3.org/2001/XMLSchema#byte> "1" ) ) ))
    	(Atom (op 43) (args
    		( <http://www.w3.org/2007/rif-builtin-predicate#is-literal-nonNegativeInteger> (  <http://www.w3.org/2001/XMLSchema#nonNegativeInteger> "1" ) ) ))
    	(Atom (op 44) (args
    		( <http://www.w3.org/2007/rif-builtin-predicate#is-literal-positiveInteger> (  <http://www.w3.org/2001/XMLSchema#positiveInteger> "1" ) ) ))
    	(Atom (op 45) (args
    		( <http://www.w3.org/2007/rif-builtin-predicate#is-literal-unsignedLong> (  <http://www.w3.org/2001/XMLSchema#unsignedLong> "1" ) ) ))
    	(Atom (op 46) (args
    		( <http://www.w3.org/2007/rif-builtin-predicate#is-literal-unsignedInt> (  <http://www.w3.org/2001/XMLSchema#unsignedInt> "1" ) ) ))
    	(Atom (op 47) (args
    		( <http://www.w3.org/2007/rif-builtin-predicate#is-literal-unsignedShort> (  <http://www.w3.org/2001/XMLSchema#unsignedShort> "1" ) ) ))
    	(Atom (op 48) (args
    		( <http://www.w3.org/2007/rif-builtin-predicate#is-literal-unsignedByte> (  <http://www.w3.org/2001/XMLSchema#unsignedByte> "1" ) ) ))
    	(Atom (op 49) (args
    		( <http://www.w3.org/2007/rif-builtin-predicate#is-literal-nonPositiveInteger> ( <http://www.w3.org/2001/XMLSchema#nonPositiveInteger> "-1" ) ) ))
    	(Atom (op 50) (args
    		( <http://www.w3.org/2007/rif-builtin-predicate#is-literal-negativeInteger> ( <http://www.w3.org/2001/XMLSchema#negativeInteger> "-1" ) )))
	(Atom (op 51) (args
    		(<http://www.w3.org/2007/rif-builtin-predicate#is-literal-PlainLiteral> (gen-literal "Hello world\\u0040en" "http://www.w3.org/1999/02/22-rdf-syntax-ns#PlainLiteral" ) )))
)

(defrule rule0
	(Atom (op  1) (args TRUE))
	(Atom (op  2) (args TRUE))
	(Atom (op  3) (args TRUE))
	(Atom (op  4) (args TRUE))
	(Atom (op  5) (args TRUE))
	(Atom (op  6) (args TRUE))
	(Atom (op  7) (args TRUE))
	(Atom (op  8) (args TRUE))
	(Atom (op  9) (args TRUE))
	(Atom (op 10) (args TRUE))
	(Atom (op 11) (args TRUE))
	(Atom (op 12) (args TRUE))
	(Atom (op 13) (args TRUE))
	(Atom (op 14) (args TRUE))
	(Atom (op 15) (args TRUE))
	(Atom (op 16) (args TRUE))
	(Atom (op 17) (args TRUE))
	(Atom (op 18) (args TRUE))
	(Atom (op 19) (args TRUE))
	(Atom (op 20) (args TRUE))
	(Atom (op 21) (args TRUE))
	(Atom (op 22) (args TRUE))
	(Atom (op 23) (args TRUE))
	(Atom (op 24) (args TRUE))
	(Atom (op 25) (args TRUE))
	(Atom (op 26) (args TRUE))
	(Atom (op 27) (args TRUE))
	(Atom (op 28) (args TRUE))
	(Atom (op 29) (args TRUE))
	(Atom (op 30) (args TRUE))
	(Atom (op 31) (args TRUE))
	(Atom (op 32) (args TRUE))
	(Atom (op 33) (args TRUE))
	(Atom (op 34) (args TRUE))
	(Atom (op 35) (args TRUE))
	(Atom (op 36) (args TRUE))
	(Atom (op 37) (args TRUE))
	(Atom (op 38) (args TRUE))
	(Atom (op 39) (args TRUE))
	(Atom (op 40) (args TRUE))
	(Atom (op 41) (args TRUE))
	(Atom (op 42) (args TRUE))
	(Atom (op 43) (args TRUE))
	(Atom (op 44) (args TRUE))
	(Atom (op 45) (args TRUE))
	(Atom (op 46) (args TRUE))
	(Atom (op 47) (args TRUE))
	(Atom (op 48) (args TRUE))
	(Atom (op 49) (args TRUE))
	(Atom (op 50) (args TRUE))
	(Atom (op 51) (args TRUE))
	=>
	(<http://white.gobo/ClipsInfoModelRulemachine1#import> "http://example.com/data-ok-import")
)
