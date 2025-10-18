### Module: js/array-foreach.js

Array foreach()

@Reference:
http://stackoverflow.com/questions/23614054/javascript-nuances-of-myarray-foreach-vs-for-loop
http://javascriptplayground.com/blog/2012/06/writing-javascript-polyfill/
http://www.2ality.com/2011/04/iterating-over-arrays-and-objects-in.html
https://developer.mozilla.org/en-US/docs/Web/JavaScript/Reference/Global_Objects/Array/forEach

- **Functions**:
  - logArrayElements(currElement, currIndex, originalArray)
    - **Usage**:
      - Call: `logArrayElements(/* currElement */, /* currIndex */, /* originalArray */)`
  - Array.prototype.forEach(callback, thisArg)
    - **Usage**:
      - Instance: `const obj = new Array(/* ...args */)`
      - Call: `obj.forEach(/* callback */, /* thisArg */)`

- **Examples from source (selected)**:


```js
// Example of forEach()
function logArrayElements(currElement, currIndex, originalArray) {
  console.log('a[' + currIndex + '] = ' + currElement);
}

// Note there is no member at 2 so it isn't visited
[2, 5, , 9].forEach(logArrayElements);
// logs:
// a[0] = 2
// a[1] = 5
// a[3] = 9
```

- **Source**: `js/array-foreach.js`
