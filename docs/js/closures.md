### Module: js/closures.js

Closures

Closure is when a function 'remembers' its lexical scope even when the function is executing outside that lexical scope. ~ Kyle Simpson

Closures are useful in hiding the implementation of functionality while still revealing the interface.

@Reference:
http://stackoverflow.com/questions/2728278/what-is-a-practical-use-for-a-closure-in-javascript
http://www.bennadel.com/blog/2134-a-random-exploration-of-closure-use-cases-in-javascript.htm
https://medium.com/written-in-code/practical-uses-for-closures-c65640ae7304#.ukk9dpjxs
https://medium.com/@nickbalestra/javascripts-lexical-scope-hoisting-and-closures-without-mystery-c2324681d4be#.bg7fk0chp

- **Functions**:
  - foo()
    - **Usage**:
      - Call: `foo()`
  - baz()
    - **Usage**:
      - Call: `baz()`
  - bam(baz)
    - **Usage**:
      - Call: `bam(/* baz */)`
  - privateFunction()
    - **Usage**:
      - Call: `privateFunction()`

- **Examples from source (selected)**:


```js
// EXAMPLE 1
function foo() {
  var bar = 'bar';

  function baz() {
    console.log(bar);
  }

  bam(baz);
}

function bam(baz) {
  // Prints 'bar' -- because baz() which is called inside bam's lexical scope has access to `bar` inside foo()
  baz();  // bar
}
foo();

// EXAMPLE 2
(function foo() {
  var bar = 'bar';
```


```js
// EXAMPLE 2
(function foo() {
  var bar = 'bar';

  setTimeout(function () {
    console.log(bar); // Prints `bar` -- Due to closures - coz setTimout's callback fn has access to foo's lexical scope.
  }, 1000)
})();

// EXAMPLE 3
(function foo() {
  var bar = 'bar';

  $('#btn').click(function () {
    console.log(bar); // Prints `bar`
  });
})();


// PRACTICAL USE CASES
```


```js
// EXAMPLE 3
(function foo() {
  var bar = 'bar';

  $('#btn').click(function () {
    console.log(bar); // Prints `bar`
  });
})();


// PRACTICAL USE CASES

// 1. To enforce public/private methods. [Classic Module Pattern]

/**
 * As you can see there, a is now an object, with a method publicfunction ( a.publicfunction() ) which calls privatefunction,
 * which only exists inside the closure.
 *
 * You can NOT call privatefunction directly (i.e. a.privatefunction() ), just publicfunction().
 */
```

- **Source**: `js/closures.js`
