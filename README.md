## CFunction Plotter

Simple C program for drawing any mathematical function.

## EXAMPLE OF USAGE

To run it just compile binary with:
```bash
make
```

and then run it with:

```bash
./plot -10 10 -10 10 "sin(x)+sin(2*x)+sin(3*x)" 0.0005
```

result:
![Preview](preview.png)

Where first two arguments are X_START and X_END values, and next to them are Y_START and Y_END values.
Then you provide expression and "step" which program will use to draw function.

Also this program uses tiny expr lib: [tinyexpr](https://github.com/codeplea/tinyexpr)
and SDL2 (so you need to install SDL on yours PC).

## INSPIRATION

I was inspired by **Daniel Hirsch** and his video: [Watch here](https://youtu.be/cTnUiXUY89o?si=oxqo9bx36o7cfTvw)

## LICENSE
LICENSE - MIT
