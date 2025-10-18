### Module: js/for-in-with-hasOwnProperty.js

for... in statement

The for...in statement iterates over the enumerable properties of an object, in arbitrary order.

Gotcha: When used with Arrays
Array indexes are just enumerable properties with integer names and are otherwise identical to general Object properties.
There is no guarantee that for...in will return the indexes in any particular order and it will return all enumerable properties, including those with non–integer names and those that are inherited.
Because the order of iteration is implementation-dependent, iterating over an array may not visit elements in a consistent order.
Therefore it is better to use a for loop with a numeric index (or Array.prototype.forEach() or the for...of loop) when iterating over arrays where the order of access is important.

- **Functions**:
  - ColoredTriangle()
    - **Usage**:
      - Call: `ColoredTriangle()`

- **Source**: `js/for-in-with-hasOwnProperty.js`
