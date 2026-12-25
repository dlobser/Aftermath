// The tour: short chapters of prose and runnable cells.
//
// Each chapter is one interpreter session. Cells run in order, so a later
// cell can use what an earlier one defined. `stops: true` marks a cell that
// is meant to end in an error. build/make_examples.cjs runs every cell and
// fails if one behaves differently from what is written here.
(function (root) {
  const c = String.raw;
  const TOUR = [
    {
      id: 'stack',
      title: 'The stack',
      parts: [
        { html: `<p class="lede">Aftermath has one central idea. Values go onto a stack, and words take what they need from the top of it.</p>
<p>There are no brackets to match and no operator precedence to remember. To add two numbers, push both and then say <code>+</code>. Press <b>Run</b> on each box as you read; the boxes on a page share one session, so later ones can use what earlier ones made.</p>` },
        { code: c`2 3 +` },
        { html: `<p>The answer is sitting on the stack, shown under the box with the top item first. A longer sum is the same thing repeated. This is (2 + 3) × 4:</p>` },
        { code: c`4 *` },
        { html: `<p><code>view</code> prints the top item and removes it. A backslash starts a comment.</p>` },
        { code: c`view                 \ prints 20 and leaves the stack empty
1 2 3                \ three items; 3 is on top` },
        { html: `<h2>Moving things around</h2>
<p>A handful of words rearrange the stack. They are the ones every stack language has.</p>
<table class="plain"><tr><th>Word</th><th>Before</th><th>After</th><th></th></tr>
<tr><td><code>dup</code> or <code>@</code></td><td><code>a</code></td><td><code>a a</code></td><td>copy the top item</td></tr>
<tr><td><code>drop</code> or <code>!</code></td><td><code>a</code></td><td></td><td>throw the top item away</td></tr>
<tr><td><code>swap</code></td><td><code>a b</code></td><td><code>b a</code></td><td>exchange the top two</td></tr>
<tr><td><code>over</code></td><td><code>a b</code></td><td><code>a b a</code></td><td>copy the second item to the top</td></tr>
<tr><td><code>rot</code></td><td><code>a b c</code></td><td><code>b c a</code></td><td>bring the third item to the top</td></tr>
<tr><td><code>clr</code></td><td><code>…</code></td><td></td><td>empty the stack</td></tr></table>` },
        { code: c`swap                 \ 1 3 2
rot                  \ 3 2 1` },
        { code: c`clr
7 dup *              \ seven squared
view` },
        { html: `<p>That is the whole evaluation model. Everything else in the language, from loops to shock spectra, is a word that takes things from the stack and may leave things behind.</p>` },
      ],
    },
    {
      id: 'names',
      title: 'Names and procedures',
      parts: [
        { html: `<p class="lede">A colon gives a name to whatever is on top of the stack. Curly braces hold a piece of program until its name is used.</p>` },
        { code: c`9.81 :g              \ a variable called g
g 2. * view` },
        { html: `<p>A name can be defined once. To change what a variable holds, write to it with an arrow. <code>--&gt;</code> stores the top of the stack, and <code>+&gt;</code> adds to what is there.</p>` },
        { code: c`1.62 --> g           \ the Moon
g view
0 :count
1 +> count
1 +> count
count view` },
        { html: `<h2>Procedures</h2>
<p>Text inside <code>{ }</code> is not run when it is read. It goes on the stack as a procedure. Give it a name and the name becomes a new word.</p>` },
        { code: c`{ dup * } :square
7 square view
{ 2. * g / sqrt } :falltime      \ seconds to fall h metres
10. falltime view` },
        { html: `<p>Defining a name twice is an error, which protects you from replacing a library word by accident. When you do mean to replace one, use two colons.</p>` },
        { code: c`{ dup dup * * } :square`, stops: true },
        { code: c`{ dup dup * * } ::square         \ now it cubes; a poor name for it
3 square view` },
      ],
    },
    {
      id: 'types',
      title: 'Numbers, strings and lists',
      parts: [
        { html: `<p class="lede">Every item on the stack has a type, and the type decides what a word does. <code>+</code> adds integers, adds reals, joins strings and sums signals.</p>
<p>A number with a decimal point is a real. One without is an integer, and integer division throws the remainder away.</p>` },
        { code: c`10 3 / view          \ integers
10. 3. / view        \ reals
10 3 mod view` },
        { html: `<p>Aftermath does not convert between the two for you. Mixing them stops the program, and the interpreter prints the documentation for the word it could not apply. That text comes from comments in the C source.</p>` },
        { code: c`1 2. +`, stops: true },
        { html: `<p>Convert with <code>cnvr</code> (to real), <code>cnvi</code> (to integer) and <code>cnvs</code> (to string). <code>fix</code> sets how many decimal places are shown.</p>` },
        { code: c`1 cnvr 2. + view
3.7 cnvi view
2 fix
"pi is about " 3.14159265 cnvs + view
4 fix` },
        { html: `<h2>Strings</h2>
<p>Strings take single or double quotes. <code>parse</code> splits one into words and leaves each on the stack.</p>` },
        { code: c`"if wishes were horses" :saying
saying length view
saying upper view
saying "horses" find view        \ is the word in there?
saying " " parse` },
        { html: `<p>Four strings are now on the stack, the last word on top. Print them from the top down:</p>` },
        { code: c`4 { view } repeat` },
        { html: `<h2>Lists</h2>
<p>Square brackets collect anything into a list. <code>forall</code> runs a procedure once for each item.</p>` },
        { code: c`[ "where you are" "there you go" ] :halves
halves length view
halves { upper view } forall
1 halves index view              \ items are numbered from zero` },
      ],
    },
    {
      id: 'control',
      title: 'Decisions and loops',
      parts: [
        { html: `<p class="lede">Control words take procedures from the stack like any other value. The condition comes first, then the code, then the word.</p>` },
        { code: c`3 :n
n 2 gt { "more than two" view } if
n 5 gt { "more than five" view }{ "five or less" view } ifelse` },
        { html: `<p>Comparisons are <code>eq ne lt le gt ge</code>, and they leave <code>true</code> or <code>false</code>. Combine them with <code>and</code>, <code>or</code> and <code>not</code>.</p>
<h2>Loops</h2>
<p><code>repeat</code> runs a procedure a set number of times. <code>for</code> takes a start, a step and an end, and pushes the counter before each pass.</p>` },
        { code: c`3 { "again" view } repeat
1 1 5 { dup * view } for         \ squares of 1 to 5
10 -5 0 { view } for             \ counting down` },
        { html: `<p><code>while</code> takes two procedures: a test and a body.</p>` },
        { code: c`1 :p
{ p 1000 lt }{ p 2 * --> p } while
p view                           \ the first power of two past 1000` },
        { html: `<h2>Choosing among several</h2>
<p><code>case</code> takes a value and a list of pairs. Each pair is a test and what to do when it holds. The class library uses this to make one word handle many types.</p>` },
        { code: c`{ dup
  [ [ { int?    } { "an integer" } ]
    [ { real?   } { "a real"     } ]
    [ { string? } { "a string"   } ]
    [ true        { "something else" } ]
  ] case view drop
} :whatis
42 whatis
4.2 whatis
"forty-two" whatis` },
      ],
    },
    {
      id: 'signals',
      title: 'Signals',
      parts: [
        { html: `<p class="lede">The reason the language exists. A signal is a time history: a start time, a time step, and a block of samples.</p>
<p>Signals are made with a size and a name, then given their timing with <code>init</code>.</p>` },
        { code: c`1000 signal :x
.001 0. 1000 x init              \ time step, start time, number of points
x view                           \ a signal prints as a short tag
x np view  x dt view  x xmax view` },
        { html: `<p><code>functionx</code> sets every sample from its time. The procedure gets the time and leaves the value. <code>functiony</code> does the same from the current value, and <code>sin</code> adds a sine wave to what is there.</p>` },
        { code: c`{ 2. * } x functionx             \ a ramp: y = 2t
2. 25. 0. x sin                  \ plus amplitude 2, 25 hz, phase 0
{ dup * } x functiony            \ then square every sample
4 fix
x max view  x min view  x mean view  x rms view` },
        { html: `<p>Arithmetic words work on whole signals. A real and a signal scales or shifts it; two signals combine sample by sample. The result replaces the signal named last.</p>` },
        { code: c`1000 signal :y
x --> y                          \ copy
-1. y *                          \ y is now -x
x y +                            \ and now zero
y rms view` },
        { html: `<h2>Looking inside</h2>
<p><code>lookup</code> reads the value at a time, interpolating between samples. <code>index</code> reads a sample by number. <code>truncate</code> copies a stretch into another signal, and <code>show</code> lists time and value.</p>` },
        { code: c`0.25 x lookup view
10 x index view
5 signal :few
0 5 x few truncate
few show` },
        { html: `<p>There are close to two hundred signal words: filters, transforms, correlations, windows, statistics, file readers. The <a href="#/ref/signal">signal section of the reference</a> lists them all.</p>` },
      ],
    },
    {
      id: 'classes',
      title: 'Classes and objects',
      parts: [
        { html: `<p class="lede">Most of Aftermath's analysis lives in a library of classes written in Aftermath itself. You can write your own the same way.</p>
<p>A class starts as a procedure that sets up an object's variables. <code>root class</code> turns it into a class, and <code>begin … end</code> adds its words.</p>` },
        { code: c`{ 0  :count
  "" :label --> label            \ the constructor takes a label from the stack
} root class :tally

tally begin
  { 1 +> count }                  :click
  { 0 --> count }                 :reset
  { label ": " + count cnvs + }   :report
end` },
        { html: `<p><code>obj</code> makes an object. A comma calls one of its words.</p>` },
        { code: c`"laps" tally obj :laps
laps,click laps,click laps,click
laps,report view` },
        { html: `<h2>Reading and writing</h2>
<p>Two word names are special. <code>reading</code> runs when the object's name is used on its own, and <code>writing</code> runs when something is sent to it with an arrow. This is how the library's analysis objects work: write a signal in, and read a spectrum out.</p>` },
        { code: c`tally begin
  { count }      :reading
  { +> count }   :writing
end
10 --> laps                      \ writing
laps view                        \ reading
laps 2 * view` },
        { html: `<h2>Using the library</h2>
<p><code>load</code> reads a class file once. Here is the power spectral density class doing exactly what was just described.</p>` },
        { code: c`"ClassPsd" load
2048 signal :x
.001 0. 2048 x init
1. 60. 0. x sin
4 256 "demo" autopsd obj :P      \ averages, transform size, a name
x --> P                          \ write a signal in
P tmax :peak :freq               \ read the spectrum out, and find its peak
1 fix
"The spectrum peaks at " freq cnvs + " hz" + view` },
        { html: `<p>The <a href="#/library">Library</a> section lists every class file, with its constructor and source.</p>` },
      ],
    },
    {
      id: 'plots',
      title: 'Plots',
      parts: [
        { html: `<p class="lede">Aftermath draws by writing PostScript. On a workstation that becomes a PDF. Here the same PostScript is drawn straight onto the page.</p>
<p>A plot needs three things: a frame on the page, something to draw, and a file to draw into. The frames are ready-made. <code>plotL11</code> is one plot on a landscape page; <code>plotL12</code> and <code>plotL22</code> are the top and bottom halves.</p>` },
        { code: c`"ClassPlots" load
2000 signal :x
.001 0. 2000 x init
{ -2. * exp } x functionx        \ a decaying envelope
plotL11 subplot obj :plot1
{ "Time (seconds)" } plot1,setXname
{ "Amplitude"      } plot1,setYname
{ "A first plot"   } plot1,setTitle

"first" StartPlot
   x --> plot1                   \ writing a signal to a subplot draws it
   closeplot
FinishPlot
FinishPlots` },
        { html: `<p>Axes scale themselves to the data. A line style and a colour said before the arrow apply to that curve, and several curves can go into one frame before <code>closeplot</code>.</p>` },
        { code: c`2000 signal :ring
x --> ring
{ swap 75.4 * sin * } ring functionxy      \ a 12 hz tone under the envelope
2000 signal :under
x --> under
-1. under *

{ "A ringing decay" } plot1,setTitle
"ring" StartPlot
   dashedline color_black    x     --> plot1
   dashedline color_black    under --> plot1
   thickline  color_burgundy ring  --> plot1
   closeplot
FinishPlot
FinishPlots` },
        { html: `<h2>Analysis objects bring their own axes</h2>
<p>A library object such as a shock spectrum knows how it likes to be drawn. Send its settings to the frame with <code>,plt</code>, then send the object.</p>` },
        { code: c`"ClassShock" load
10. 2. 200. 80 "ring" ashock obj :S        \ Q, f1, f2, how many, a name
ring --> S
3 S,Scalex,setLog
3 S,Scaley,setLog

plotL12 subplot obj :top
plotL22 subplot obj :bottom
{ "Acceleration (g's)" } top,setYname
{ "The decay, and what it does to things tuned near 12 hz" } top,setTitle
"srs" StartPlot
   mediumline color_black ring --> top
   closeplot
   S,plt --> bottom
   thickline color_burgundy S --> bottom
   closeplot
FinishPlot
FinishPlots` },
        { html: `<p>Under each picture there are buttons to save it as SVG, or as the PostScript Aftermath actually wrote. The line styles are <code>hairline thinline mediumline thickline dashedline dottedline longdashline chaindashline solidcircles opencircles</code>, and the colours are words beginning <code>color_</code>.</p>` },
      ],
    },
    {
      id: 'help',
      title: 'Help and errors',
      parts: [
        { html: `<p class="lede">Ask Aftermath for a word it has never heard and it answers in its own voice.</p>` },
        { code: c`frobnicate`, stops: true },
        { html: `<p>An error stops the program and leaves the stack as it was, so you can look at what went wrong. Nothing is lost: define the word and carry on.</p>` },
        { code: c`{ "consider it frobnicated" view } :frobnicate
frobnicate` },
        { html: `<h2>Asking for help</h2>
<p>A question mark in front of a word shows its documentation. Because a word can mean different things for different types, help is looked up for the type on top of the stack.</p>` },
        { code: c`4. ?sqrt
clr` },
        { html: `<p><code>words</code> lists what can be done with the item on top of the stack. With a real number there:</p>` },
        { code: c`4. words
clr` },
        { html: `<p>When a word does not exist for the type on top of the stack, Aftermath says so and names the classes where it does. Here <code>init</code> is missing the signal it should set up, so it finds an integer on top.</p>` },
        { code: c`.001 0. 100 init`, stops: true },
        { html: `<h2>The = word</h2>
<p>Many words change a signal or vector in place and leave nothing on the stack. Each one remembers its result, and <code>=</code> pushes it. Written straight after a word, as in <code>sort=</code>, it reads as one step. The reference shows these results on a separate line marked with an equals sign.</p>` },
        { code: c`4 signal :s
1. 0. 4 s init
{ 3. swap - } s functionx
s show
s sort= show                     \ sort in place, then show what was sorted` },
        { html: `<p>From here, the <a href="#/examples">examples</a> are complete programs to take apart, and the <a href="#/play">workbench</a> is an empty page.</p>` },
      ],
    },
  ];
  if (typeof module === 'object' && module.exports) module.exports = TOUR;
  else root.TOUR = TOUR;
})(typeof self !== 'undefined' ? self : this);
