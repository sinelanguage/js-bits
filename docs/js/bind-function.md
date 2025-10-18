### Module: js/bind-function.js

Function.prototype.bind()

Polyfill implementation below

@Reference:
https://www.smashingmagazine.com/2014/01/understanding-javascript-function-prototype-bind/
http://stackoverflow.com/a/10115970/1672655
http://ejohn.org/apps/learn/#86

- **Functions**:
  - Button(content)
    - **Usage**:
      - Call: `Button(/* content */)`
  - sum(a, b)
    - **Usage**:
      - Call: `sum(/* a */, /* b */)`
  - Function.prototype.bind()
    - **Usage**:
      - Instance: `const obj = new Function(/* ...args */)`
      - Call: `obj.bind()`
  - Button.prototype.click()
    - **Usage**:
      - Instance: `const obj = new Button(/* ...args */)`
      - Call: `obj.click()`

- **Examples from source (selected)**:


```js
// Example showing binding some parameters
var sum = function (a, b) {
  return a + b;
};

var add5 = sum.bind(null, 5);
console.log(add5(10));  // 15
```

- **Source**: `js/bind-function.js`
