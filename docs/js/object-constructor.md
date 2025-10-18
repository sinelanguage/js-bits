### Module: js/object-constructor.js

Objects: In Detail
An object is an unordered list of primitive data types (and sometimes reference data types) that is stored as a series of name-value pairs.
Each item in the list is called a property (functions are called methods).

@Reference:
http://javascriptissexy.com/javascript-objects-in-detail/
https://css-tricks.com/understanding-javascript-constructors/
http://stackoverflow.com/a/14172862/1672655

- **Functions**:
  - Fruit(theColor, theSweetness, theFruitName, theNativeToLand)
    - **Usage**:
      - Call: `Fruit(/* theColor */, /* theSweetness */, /* theFruitName */, /* theNativeToLand */)`
  - Fruit()
    - **Usage**:
      - Call: `Fruit()`
  - HigherLearning()
    - **Usage**:
      - Call: `HigherLearning()`
  - Book(name)
    - **Usage**:
      - Call: `Book(/* name */)`
  - Fruit.prototype.showName()
    - **Usage**:
      - Instance: `const obj = new Fruit(/* ...args */)`
      - Call: `obj.showName()`
  - Fruit.prototype.nativeTo()
    - **Usage**:
      - Instance: `const obj = new Fruit(/* ...args */)`
      - Call: `obj.nativeTo()`

- **Source**: `js/object-constructor.js`
