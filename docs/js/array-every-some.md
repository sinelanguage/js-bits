### Module: js/array-every-some.js

Array every() and some() (instead of forEach)

Another limitation with forEach is that you can’t break out of the loop (and no, using exceptions doesn’t count).
As a result, I’ve seen developers either revert back to for loops when needing to be able to break out,
or needlessly iterate over extraneous array elements.

A better solution exists in the form of the lesser known every() and some() array iteration methods.
every iterates until the provided callback returns false, and some iterates until the provided callback returns true.

Both every and some have the same browser support as forEach.

@Reference:
http://engineering.wix.com/2015/04/21/javascript-the-extra-good-parts/
https://coderwall.com/p/_ggh2w/the-array-native-every-filter-map-some-foreach-methods

- **Functions**:
  - isBigEnough(element)
    - **Usage**:
      - Call: `isBigEnough(/* element */)`
  - isBigEnough2(element)
    - **Usage**:
      - Call: `isBigEnough2(/* element */)`

- **Source**: `js/array-every-some.js`
