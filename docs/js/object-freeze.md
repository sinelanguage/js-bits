### Module: js/object-freeze.js

The Object.freeze() method freezes an object: that is, prevents new properties from being added to it;
prevents existing properties from being removed; and prevents existing properties, or their enumerability, configurability, or writability, from being changed.
In essence the object is made effectively immutable. The method returns the object being frozen.

Gotcha:
If the frozen object has values that are objects, they can still be modified, unless they are frozen as well.
The freeze is SHALLOW.

@Reference:
https://developer.mozilla.org/en-US/docs/Web/JavaScript/Reference/Global_Objects/Object/freeze
http://adripofjavascript.com/blog/drips/immutable-objects-with-object-freeze.html

- **Functions**:
  - deepFreeze(obj)
    - **Usage**:
      - Call: `deepFreeze(/* obj */)`

- **Source**: `js/object-freeze.js`
