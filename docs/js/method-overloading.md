### Module: js/method-overloading.js

Method/Function Overloading
A way of mapping a single function call to multiple functions based upon the arguments they accept

@Reference:
http://ejohn.org/blog/javascript-method-overloading/
http://ejohn.org/apps/learn/#90

Explanation:
http://stackoverflow.com/a/30989908/1672655
http://stackoverflow.com/a/18122417/1672655

Best practises: http://stackoverflow.com/questions/456177/function-overloading-in-javascript-best-practices

- **Functions**:
  - addMethod(object, name, fn)
    - **Usage**:
      - Call: `addMethod(/* object */, /* name */, /* fn */)`
  - Ninjas()
    - **Usage**:
      - Call: `Ninjas()`

- **Examples from source (selected)**:


```js
//  USAGE
//
//  var ninjas = new Ninjas();
//  ninjas.find().length == 3
//  ninjas.find("Sam").length == 1
//  ninjas.find("Dean", "Edwards").length == 1
//  ninjas.find("Alex", "X", "Russell") == null
```

- **Source**: `js/method-overloading.js`
