// `->-> u` returns from t, then diverts to u: u is not a tunnel, so its `->->` is an error
// (inkle's runtime: "Found tunnel onwards statement (->->), when expected end of flow").
-> start
=== start
-> t ->
Back in start.
-> END
=== t
In t.
->-> u
=== u
In u.
->->
