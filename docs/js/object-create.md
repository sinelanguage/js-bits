### Module: js/object-create.js

Object.create()

JavaScript provides multiple methods for creating new object instances.
To this day, the new operator appears to remain the most popular method,
even though it’s arguably the most problematic and least flexible approach.

The Object.create method provides an improved alternative to the new operator,
with the following benefits:
- You can explicitly specify, at object creation time, the object that will be the prototype of the newly created object.
- You can create objects that have no prototype by specifying null as the prototype.
  This is something that can’t otherwise be done. This can be useful when using an object as a dictionary, for example.
- You can easily specify the properties of the newly created object,
  including their descriptors: configurable, enumerable, and writable.

  Enumerable: I can access to all of them using a for..in loop. Also, enumerable property keys of an object are returned using Object.keys method.
  Writable: I can modify their values, I can update a property just assigning a new value to it: ob.a = 1000;
  Configurable: If set to false, the properties can't be removed using the delete operator. I can modify the behavior of the property, so I can make them non-enumerable, non-writable or even non-configurable if I feel like doing so.

  Object.create() has been available in all browsers since IE9.

  @Reference:
  http://engineering.wix.com/2015/04/21/javascript-the-extra-good-parts/
  http://arqex.com/967/javascript-properties-enumerable-writable-configurable
  http://stackoverflow.com/questions/2709612/using-object-create-instead-of-new

- **Functions**:
  - F()
    - **Usage**:
      - Call: `F()`
  - UserA(nameParam)
    - **Usage**:
      - Call: `UserA(/* nameParam */)`
  - UserA.prototype.sayHello()
    - **Usage**:
      - Instance: `const obj = new UserA(/* ...args */)`
      - Call: `obj.sayHello()`

- **Source**: `js/object-create.js`
