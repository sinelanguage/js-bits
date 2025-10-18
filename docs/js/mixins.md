### Module: js/mixins.js

JavaScript Mixins - What are they?

In general computer science, a mixin is a class that defines a set of functions relating to a type (e.g. Person, Circle, Observer).
Mixins classes are usually considered abstract in that they will not themselves be instantiated
– instead their functions are copied (or ‘borrowed’) by concrete classes as a means of ‘inheriting’ behaviour without entering into a formal relationship with the behaviour provider.

OK but this is JavaScript, and we have no classes (atleast until ES5).
This is actually a good thing because it means we can use objects (instances) instead, which offer clarity and flexibility:
our mixin can be a regular object, a prototype, a function – whatever, and the mixin process becomes transparent and obvious.

@Reference:
https://javascriptweblog.wordpress.com/2011/05/31/a-fresh-look-at-javascript-mixins/
https://lostechies.com/derickbailey/2012/10/07/javascript-mixins-beyond-simple-object-extension/
http://raganwald.com/2014/04/10/mixins-forwarding-delegation.html
http://bob.yexley.net/dry-javascript-with-mixins/
https://medium.com/@dan_abramov/mixins-are-dead-long-live-higher-order-components-94a0d2f9e750#.osy5v7ih0

- **Functions**:
  - mixInto(target, source, methodNames)
    - **Usage**:
      - Call: `mixInto(/* target */, /* source */, /* methodNames */)`

- **Source**: `js/mixins.js`
