### Module: js/object-oriented.js

Object Oriented Programming in JavaScript

Prototype-based programming is an OOP model that doesn't use classes, but rather it first accomplishes the behavior of any class and then reuses it (equivalent to inheritance in class-based languages)
by decorating (or expanding upon) existing prototype objects. (Also called classless, prototype-oriented, or instance-based programming.)

Inheritance
Inheritance is a way to create a class as a specialized version of one or more classes (JavaScript only supports single inheritance).
The specialized class is commonly called the child, and the other class is commonly called the parent.
In JavaScript you do this by assigning an instance of the parent class to the child class, and then specializing it.
In modern browsers you can also use Object.create to implement inheritance.

Polymorphism
Polymorphism is the presentation of one interface for multiple data types.
For example, integers, floats, and doubles are implicitly polymorphic: regardless of their different types, they can all be added, subtracted, multiplied, and so on.
In the case of OOP, by making the class responsible for its code as well as its own data, polymorphism can be achieved in that each class has its own function that (once called) behaves properly for any object.

Encapsulation
Encapsulation is the packing of data and functions into one component (for example, a class) and then controlling access to that component to make a "blackbox" out of the object.
Because of this, a user of that class only needs to know its interface (that is, the data and functions exposed outside the class), not the hidden implementation.
This allows us to abstract or localize specific set of functionalities on objects.

Why Encapsulation?
When you simply want to create an object just to store some data, and it is the only object of its kind, you can use an object literal and create your object.
This is quite common and you will use this simple pattern often.
However, whenever you want to create objects with similar functionalities (to use the same methods and properties),
you encapsulate the main functionalities in a Function and you use that Function’s constructor to create the objects. This is the essence of encapsulation.

@Reference:
https://developer.mozilla.org/en-US/docs/Web/JavaScript/Introduction_to_Object-Oriented_JavaScript
http://javascriptissexy.com/oop-in-javascript-what-you-need-to-know/
http://stackoverflow.com/questions/8453887/why-is-it-necessary-to-set-the-prototype-constructor
http://www.toptal.com/javascript/javascript-prototypes-scopes-and-performance-what-you-need-to-know

- **Functions**:
  - User(theName, theEmail)
    - **Usage**:
      - Call: `User(/* theName */, /* theEmail */)`
  - F()
    - **Usage**:
      - Call: `F()`
  - Student(firstName, subject)
    - **Usage**:
      - Call: `Student(/* firstName */, /* subject */)`
  - Person(firstName)
    - **Usage**:
      - Call: `Person(/* firstName */)`
  - Person.prototype.walk()
    - **Usage**:
      - Instance: `const obj = new Person(/* ...args */)`
      - Call: `obj.walk()`
  - Person.prototype.sayHello()
    - **Usage**:
      - Instance: `const obj = new Person(/* ...args */)`
      - Call: `obj.sayHello()`
  - Student.prototype.sayHello()
    - **Usage**:
      - Instance: `const obj = new Student(/* ...args */)`
      - Call: `obj.sayHello()`
  - Student.prototype.sayGoodBye()
    - **Usage**:
      - Instance: `const obj = new Student(/* ...args */)`
      - Call: `obj.sayGoodBye()`

- **Examples from source (selected)**:


```js
// Example usage:
var student1 = new Student("Janet", "Applied Physics");
student1.sayHello();   // "Hello, I'm Janet. I'm studying Applied Physics."
student1.walk();       // "I am walking!"
student1.sayGoodBye(); // "Goodbye!"

// Check that instanceof works correctly
console.log(student1 instanceof Person);  // true
console.log(student1 instanceof Student); // true
```

- **Source**: `js/object-oriented.js`
