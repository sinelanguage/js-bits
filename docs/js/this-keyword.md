### Module: js/this-keyword.js

The elusive `this` keyword in JS

@Reference:
http://stackoverflow.com/questions/3127429/how-does-the-this-keyword-work
http://stackoverflow.com/a/33979892/1672655
http://stackoverflow.com/a/17514482/1672655
http://javascriptissexy.com/understand-javascripts-this-with-clarity-and-master-it/
http://www.sitepoint.com/mastering-javascripts-this-keyword/
http://www.quirksmode.org/js/this.html

- **Functions**:
  - testThis()
    - **Usage**:
      - Call: `testThis()`
  - Thing()
    - **Usage**:
      - Call: `Thing()`
  - Listener()
    - **Usage**:
      - Call: `Listener()`
  - add(inc1, inc2)
    - **Usage**:
      - Call: `add(/* inc1 */, /* inc2 */)`
  - Listener.prototype.handleClick(event)
    - **Usage**:
      - Instance: `const obj = new Listener(/* ...args */)`
      - Call: `obj.handleClick(/* event */)`

- **Source**: `js/this-keyword.js`
