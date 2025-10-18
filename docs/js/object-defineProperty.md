### Module: js/object-defineProperty.js

Object.defineProperty()

Enumerable:
I can access to all of them using a for..in loop. Also, enumerable property keys of an object are returned using Object.keys method.

Writable:
I can modify their values, I can update a property just assigning a new value to it: ob.a = 1000;

Configurable:
I can modify the behavior of the property, so I can make them non-enumerable, non-writable or even non-configurable
if I feel like doing so. Configurable properties are the only ones that can be removed using the delete operator.

https://developer.mozilla.org/en-US/docs/Web/JavaScript/Reference/Global_Objects/Object/defineProperty
http://x-team.com/2015/02/es5-object-defineproperty-method/
http://arqex.com/967/javascript-properties-enumerable-writable-configurable

- **Functions**:
  - Person(first, last)
    - **Usage**:
      - Call: `Person(/* first */, /* last */)`

- **Source**: `js/object-defineProperty.js`
