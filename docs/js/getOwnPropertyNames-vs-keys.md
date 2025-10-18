### Module: js/getOwnPropertyNames-vs-keys.js

What's the difference between Object.getOwnPropertyNames and Object.keys

There is a little difference.
Object.getOwnPropertyNames(a) returns all own properties of the object a.
Object.keys(a) returns all enumerable own properties.

It means that if you define your object properties without making some of them enumerable: false these two methods will give you the same result.

- **Source**: `js/getOwnPropertyNames-vs-keys.js`
