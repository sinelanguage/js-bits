### Module: js/currying.js

Currying
Currying refers to the process of transforming a function with multiple arity (# or args a fn accepts) into the same function with less arity.

Briefly, currying is a way of constructing functions that allows partial application of a function’s arguments.
What this means is that you can pass all of the arguments a function is expecting and get the result,
or pass a subset of those arguments and get a function back that’s waiting for the rest of the arguments. It really is that simple.

Currying vs Partial Application
“Currying is the decomposition of a polyadic function into a chain of nested unary functions.
Thus decomposed, you can partially apply one or more arguments, although the curry operation itself does not apply any arguments to the function.”

“Partial application is the conversion of a polyadic function into a function taking fewer arguments arguments by providing one or more arguments in advance.”

@Reference:
http://www.sitepoint.com/currying-in-functional-javascript/
http://www.2ality.com/2011/09/currying-vs-part-eval.html
https://medium.com/@kbrainwave/currying-in-javascript-ce6da2d324fe#.nhp2e7pcm
https://medium.com/@kevincennis/currying-in-javascript-c66080543528#.bnk4cy1m0
http://raganwald.com/2013/03/07/currying-and-partial-application.html
http://ejohn.org/blog/partial-functions-in-javascript/
http://stackoverflow.com/questions/113780/javascript-curry-what-are-the-practical-applications
http://conceptf1.blogspot.com/2014/03/currying-in-javascript.html
https://www.youtube.com/watch?v=iZLP4qOwY8I
https://egghead.io/lessons/javascript-what-is-currying

- **Functions**:
  - curryIt(uncurriedFn)
    - **Usage**:
      - Call: `curryIt(/* uncurriedFn */)`
  - curryIt(fn)
    - **Usage**:
      - Call: `curryIt(/* fn */)`
  - vol(l, b, h)
    - **Usage**:
      - Call: `vol(/* l */, /* b */, /* h */)`
  - curryIt(fn)
    - **Usage**:
      - Call: `curryIt(/* fn */)`
  - add()
    - **Usage**:
      - Call: `add()`
  - greet(greeting, name)
    - **Usage**:
      - Call: `greet(/* greeting */, /* name */)`
  - greetCurried(greeting)
    - **Usage**:
      - Call: `greetCurried(/* greeting */)`
  - greeter(greeting, separator, emphasis, name)
    - **Usage**:
      - Call: `greeter(/* greeting */, /* separator */, /* emphasis */, /* name */)`
  - f()
    - **Usage**:
      - Call: `f()`
  - f(a)
    - **Usage**:
      - Call: `f(/* a */)`

- **Examples from source (selected)**:


```js
// Usage
var greeter = function (greeting, separator, emphasis, name) {
  console.log(greeting + separator + name + emphasis);
};
var greetHello = curryIt(greeter, "Hello", ", ", ".");
greetHello("Heidi"); //"Hello, Heidi."
greetHello("Eddie"); //"Hello, Eddie."


// curryIt --- BETTER VERSION
// Reference: https://medium.com/@kevincennis/currying-in-javascript-c66080543528#.bnk4cy1m0
function curryIt(fn) {
  var arity = fn.length;
  return (function resolver() {
    var memory = Array.prototype.slice.call(arguments);
    return function () {
      var local = memory.slice(), next;
      Array.prototype.push.apply(local, arguments);
      next = local.length >= arity ? fn : resolver;
      return next.apply(null, local);
```


```js
// EXAMPLE
var l = 2, b = 3, h = 4;
var curriedVol = curryIt(vol);
var area = curriedVol(l)(b);
var volume = area(h);
console.log('Volume: ', volume);

function vol(l, b, h) {
  return l * b * h;
}

// My version -- It worked in the first run :)
function curryIt(fn) {
  var arity = fn.length;
  var params = [];
  return function handler() {
    var args = Array.prototype.slice.call(arguments);
    Array.prototype.push.apply(params, args); // OR params.push.apply(this, args);

    if (params.length === arity) {
```

- **Source**: `js/currying.js`
