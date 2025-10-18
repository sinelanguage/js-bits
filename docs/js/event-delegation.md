### Module: js/event-delegation.js

Event Delegation in Vanilla JS

JSFiddle:
https://jsfiddle.net/vasanthkay/sokgevhr/7/

@Reference:
Excellent Article:
http://codepen.io/32bitkid/post/understanding-delegated-javascript-events

- **Functions**:
  - delegate(criteria, listener)
    - **Usage**:
      - Call: `delegate(/* criteria */, /* listener */)`
  - buttonsFilter(elem)
    - **Usage**:
      - Call: `buttonsFilter(/* elem */)`
  - buttonHandler(e)
    - **Usage**:
      - Call: `buttonHandler(/* e */)`

- **Examples from source (selected)**:


```js
// Example of Event Delegation
// Custom filter to check for required DOM elements
var buttonsFilter = function (elem) {
  return (elem instanceof HTMLElement) && elem.matches(".btn");
  // OR
  // For < IE9
  // return elem.classList && elem.classList.contains('btn');
};

var buttonHandler = function (e) {
  var button = e.delegateTarget;
  var hasActiveClass = button.classList.contains('active');

  if (!hasActiveClass(button)) {
    button.classList.add('active');
  } else {
    button.classList.remove('active');
  }
};
```

- **Source**: `js/event-delegation.js`
