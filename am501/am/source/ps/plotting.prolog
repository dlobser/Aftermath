%!PS-Adobe-1.0
%%Creator:       Greg Lobser
%%Title:         Scientific/engineering plotting
%%CreationDate:  December 15, 1988
%%Pages:         (atend)
%%DocumentFonts: (atend)
%%BoundingBox:   (atend)
%%EndComments

%--------------- Variable declarations ---------------

/PlotDict 500 dict def PlotDict begin

/point  { 72 div }    def
/str    { 20 string } def
/picstr 1 string      def

%% Variables which are set by defined functions - not to be set
%% by the user:

/0hgt           0.0   store % (height of the "0" character)
/adjust1        0     store % Correct top space of text box
/dottedgrids    0     store % 1: dotted grids 0: solid grids
/colorgrids     0     store % 1: colored grids 0: black grids
/colorlines     0     store % 1: colored lines 0: black lines
/ifxlabels      0     store % 0: draw xlabels  1: don't
/ifylabels      0     store % 0: draw ylabels  1: don't
/symalph        0     store % (used by symbol)
/symold         0     store % symbol # initialized
/sizeold        0     store % 
/symlold        0     store % 
/symfold        0     store % 
/symrad         0     store % (used by symbol)
/symside        0     store % (used by symbol)
/ylmax          0     store % max y-label size
/zlmax          0     store % max z-label size

%% Accessible variables which are set by higher level commands:

%%----- Set by "setline"
/dbdash        11               store % Line dash pattern
/dbgray         0               store % line color (0 = black)
/dbsize        .08              store % symbol diameter (inches)
/dbsym          4               store % current symbol #
/dbsymf         1               store % gray-scale for symbol fill
/dbsyml         0               store % gray-scale for symbol outline
/dbthick        1.5 point       store % line thickness - curves

%%----- Set by "setgridcolor"

/gridr 1 store % Grid line - red
/gridg 1 store % Grid line - green
/gridb 1 store % Grid line - blue

%%----- Set by "setlinecolor"

/liner 1 store % Line - red
/lineg 1 store % Line - green
/lineb 1 store % Line - blue

%%----- Set by "setplotcolor"

/plotr 1 store % Line - red
/plotg 1 store % Line - green
/plotb 1 store % Line - blue

%%----- Set by "setmargincolor"

/marginr 1 store % Line - red
/marging 1 store % Line - green
/marginb 1 store % Line - blue

%%----- Set by "setframe"
/fthick         0               store % line thickness - subplot frame
/fx1            2.25            store % x page coord - LL frame corner
/fx             4               store % x size of subplot frame
/fx2            2.25            store % (x page coord - ur frame corner)
/fy1            4               store % y page coord - LL frame corner
/fy             3               store % y size of subplot frame
/fy2            4               store % (y page coord - ur frame corner)

%%----- Set by "setgrid
/nxtics         5               store % # of minor divisions (x-axis)
/nytics         5               store % # of minor divisions (y-axis)

%%----- Set by "settab
/Tab		0.50  store % tab space

%%----- Set by "setaxes"
/sx1            0               store % lower bound on x-axis
/sx2            1.0             store % upper bound on x-axis
/sxd            0.1             store % major division size on x-axis
/sy1            0               store % lower bound on y-axis
/sy2            1.0             store % upper bound on y-axis
/syd            0.1             store % major division size on y-axis

%% Variables which may be accessed and set by the user:

/dbpolygray     0.9             store % gray for filled polygons
/ihgt           9 point         store % character height: labels
/legtitle      ()               store % legend title
/leghgt         10              store % character height of legend
/nhgt           12 point        store % character height: x&y axis title
/symlinethick   .01             store % line thickness - symbol outline
/thgt           12 point        store % character height: subplot title
/ticthick       0.003           store % thickness of tic marks
/TIC            0.06            store % major tic size (inches)
/Tic            0.05            store % major tic size (inches)
/tic            0.04            store % minor tic size (inches)
/tspace         0.15            store % distance:  frame - subplot title
/txthgt         12 point        store % Height of text font
/xispace        0.05            store % distance:  frame - x labels
/xnspace        0.20            store % distance:  frame - x title
/yispace        0.05            store % distance:  frame - y labels
/ynspace        0.15            store % distance:  frame - y title
/ynspace3d      0.15            store % distance:  frame3d - y title

%--------------- Word Definitions ---------------
%/L ( sx sy --- ) "lineto" rounded off to device coordinates
 /L { transform round exch round exch itransform lineto } def

%/M ( sx sy --- ) "moveto" rounded off to device coordinates
 /M { transform round exch round exch itransform moveto } def

%/axescoord ( --- )  Enter axes coordinate system (eng. units)
 /axescoord {
  framecoord fx lx2 lx1 sub div
  fy ly2 ly1 sub div scale
  lx1 neg ly1 neg    translate } bind def

%%/clipframe  ( --- ) specify clipping about current frame
 /clipframe {
  PlotDict begin
     clipped 0 eq {
        1 /clipped Store
        gsave
           framecoord newpath
           0  0  moveto
           fx 0  lineto
           fx fy lineto
           0  fy lineto
           closepath clip newpath
        } if
  end
} bind def

%%/colorImage ( x1 y1 x2 y2 width height nbits --- ) Display an image
 /colorImage {
  PlotDict begin
     /Nbits exch store
     /HSize exch store
     /WSize exch store
     syd 0 eq { ln } if /yyy2  exch store
     sxd 0 eq { ln } if /xxx2  exch store
     syd 0 eq { ln } if /yyy1  exch store
     sxd 0 eq { ln } if /xxx1  exch store
     axescoord
     xxx1 yyy1 translate
     xxx2 xxx1 sub yyy2 yyy1 sub scale
%    WSize HSize Nbits [ WSize 0 0 HSize 0 0 ]
     WSize HSize Nbits [ 0 HSize WSize 0 0 0 ]
     { currentfile picstr readhexstring pop }
     false 3
     colorimage
     drawframe
     drawaxes
  end
} bind def

%%/colorlegbox  ( [[...][...]] x y --- ) Construct a legend box
 /colorlegbox {
  PlotDict begin
     jx jy -1 setjustify
     pagecoord moveto
     t1font
     dup colorsizelegblock
     leghgt point /txthgt Store tfont
     hleg bmargin add /bysize Store
     wleg sleg 2 mul bmargin add add /bxsize Store
     bxsize bysize rblockmove
     gsave
        bxsize 0 rlineto
        0 bysize neg rlineto
        bxsize neg 0 rlineto
        closepath
        gsave
           1 setgray fill
        grestore
        boxthick setlinewidth 0 setgray stroke
     grestore
     0 adjust1 rmoveto
     0 bmargin 2 div neg rmoveto currentpoint
     bxsize 2 div 0 rmoveto 
     legtitle () ne{legtitle cwrite} if
     Leghgt point neg 1.5 mul add exch sleg 2 mul add exch moveto
     bmargin 2 div 0  rmoveto
     { aload pop
       lwrite setline setlinecolor
       currentpoint
          dbsize 1.5 mul neg
          (X) stringheight adjust1 sub 2 div rmoveto
          drawsymbol
       moveto
       0 legspace rmoveto currentpoint
       bxsize bmargin sub sleg 2 mul sub 0 
       dbthick 0 gt { rlineto LS } { rmoveto } ifelse
       moveto 0 legspace rmoveto
     } forall 
  end
} def

%/colorsizelegblock  ( [[ thick dash gray symbol fill (text)] [...]] --- x y)
 /colorsizelegblock {
  legtitle stringwidth pop Leghgt mul
  (L) stringheight dup
  neg 1 point add Leghgt mul /adjust1 Store Leghgt mul 1.5 mul
  adjust1 sub 0
  4 -1 roll
  false /legsym Store
  { aload pop
   10 1 roll setline pop pop pop
    stringwidth pop leghgt mul         4 -1 roll max
    leghgt point legspace 2 mul sub    4 -1 roll add
    dbsym 0 ne { dbsize } { 0 } ifelse 4 -1 roll max
  }forall
  /sleg Store
  /hleg Store
  /wleg Store
}def

%/cpolygons { --- } draw lines only between points and fill with color
 /cpolygons {
  PlotDict begin
    /DFexe { moveto } def
    /Dexe  { lineto } def
    /DLexe { lineto MFC } def 
  end
} def

%/cwrite ( string --- )  write centered about current point; move down
 /cwrite {
  write1 stringwidth pop 2 div neg 0 rmoveto show moveto } def

%/dash  ( N --- ) set dash pattern from a single integer
 /dash {
  [ exch split ] 0 setdash } def

%/debug ( any --- ) immediately display (any) to user
%/debug { gsave 
% 12 point /txthgt Store tfont 
% str cvs .1 8.0 moveto show grestore } bind def
/bug { dup str cvs print (\n) print } def

%%/D ( sx sy --- ) changeable line drawing routine
 /D {
  ly exch lx exch Dexe } bind def

%/Dexe ( sx sy --- ) executable portion of D
 /Dexe {
  lineto } def

%%/DF ( sx sy --- ) setup first point for drawing
 /DF {
  PlotDict begin
     axescoord
     ly exch lx exch DFexe 
} def

%/DFexe ( sx sy --- ) executable portion of DF
 /DFexe {
  moveto } def

%%/DL ( sx sy --- ) changeable line drawing routine (last call)
 /DL {
  ly exch lx exch DLexe 
  end
} def

%/DLexe (sx sy --- ) executable portion of DL
 /DLexe {
  lineto LS } def

%/dmod  ( x y --- I J ) integer divide with remainder
 /dmod {
  exch cvi exch cvi
  2 copy idiv
  3 1 roll mod } def

%%/drawaxes ( --- ) draw axes (log or lin) with labels and titles
 /drawaxes {
  PlotDict begin
     0 setlinewidth
     ifont
     xaxis1  xaxis2 yaxis1 yaxis2 
     drawframe
  end
} def

%%/drawxaxis ( --- ) draw x-axis (log or lin) with labels and titles
 /drawxaxis {
  PlotDict begin
     0 setlinewidth
     ifont
     xaxis1
  end
} def

%/drawBlank ( --- ) draw an opaque area with no border
 /drawBlank {
  PlotDict begin
     gsave
     pagecoord newpath
     3 index 3 index moveto
     1 index 3 index lineto
     1 index 1 index lineto
     3 index 1 index lineto
     pop pop pop pop
     closepath
     1 setgray fill
     grestore
  end
} bind def

%/drawframe ( --- ) draw a transparent frame around current subplot area
 /drawframe {
  PlotDict begin
     framecoord
     newpath fthick setlinewidth
     0  0  moveto
     fx 0  lineto
     fx fy lineto
     0  fy lineto
     closepath
     0 setgray
     stroke 
  end
} bind def
 
%/drawFrame ( --- ) draw an opaque frame around current subplot area
 /drawFrame {
  PlotDict begin
     framecoord
     newpath fthick setlinewidth
     0  0  moveto
     fx 0  lineto
     fx fy lineto
     0  fy lineto
     closepath
     gsave plotr plotg plotb setrgbcolor fill grestore 
     0 setgray
     stroke 
  end
} bind def

%/drawPoly ( t/f thick x1 y1 x2 y2 ) draw rectangle optional fill, optional line
 /drawPoly {
  PlotDict begin
     newpath pagecoord
     1 sub 3 1 roll moveto
     { lineto } repeat closepath
     exch
     { gsave marginr marging marginb setrgbcolor fill grestore } if
     dup .0001 gt
     { setlinewidth 0 setgray stroke } { pop newpath } ifelse 
  end
} bind def

%/drawptline ( sx sy --- ) draw line to sx,sy ; draw symbol at old point
 /drawptline {
  currentpoint
  swap2
  lineto currentpoint swap2
  LS
  moveto drawsymbol
  moveto } bind def

%/drawSymbol ( sx sy --- ) draw a symbol at sx,sy if (dbsym>0)
 /drawSymbol {
  moveto
  dbsym 0 gt { symbol } if } bind def

%/drawsymbol ( --- ) draw a symbol at the current point if (dbsym>0)
 /drawsymbol {
  dbsym 0 gt { symbol } if } bind def

%/drawX1 ( sx --- ) draw major grid line or tic mark at sx
 /drawX1 {
  dup dup lx drawX1x
  ifxlabels 0 eq {
    axescoord lx ly1 moveto xlabel
  }{ pop pop }ifelse
 } bind def

%/drawX1x ( sx --- ) branch for drawX1
 /drawX1x {
  drawxTic1 } def

%/drawx1 ( sx --- ) draw minor grid line or tic mark at sx
 /drawx1 {
  lx drawx1x } bind def

%/drawx1x ( sx --- ) branch for drawx1
 /drawx1x {
  drawxtic1 } def

%/drawX2 ( sx --- ) draw major grid line or tic mark at sx
 /drawX2 {
  lx drawX2x } bind def

%/drawX2x ( sx --- ) branch for drawX2
 /drawX2x {
  drawxTic2 } def

%/drawx2 ( sx --- ) draw minor grid line or tic mark at sx
 /drawx2 {
  lx drawx2x } bind def

%/drawx2x ( sx --- ) branch for drawx2
 /drawx2x {
  drawxtic2 } def

%/drawxgrid ( sx --- ) draw grid line at sx
 /drawxgrid {
  dup
  axescoord  ly1 M
  framecoord 0 fy  RL 0.003 setlinewidth
  dottedgrids 1 eq { [ 1 pixel 4 pixel ] 0 setdash } if
  colorgrids  1 eq { gridr gridg gridb setrgbcolor }if
  stroke
  dup drawxTIC1 drawxTIC2
  [] 0 setdash } bind def

%/drawxTIC1 ( sx --- ) draw major tic mark on lower x-axis at sx
 /drawxTIC1 {
  axescoord  ly1 M
  framecoord 0 setgray ticthick setlinewidth 0 TIC RL stroke } bind def

%/drawxTic1 ( sx --- ) draw major tic mark on lower x-axis at sx
 /drawxTic1 {
  axescoord  ly1 M
  framecoord 0 setgray ticthick setlinewidth 0 Tic RL stroke } bind def

%/drawxtic1 ( sx --- ) draw minor tic mark on lower x-axis at sx
 /drawxtic1 {
  axescoord  ly1 M
  framecoord 0 tic RL stroke } bind def

%/drawxTIC2 ( sx --- ) draw major tic mark on upper x-axis at sx
 /drawxTIC2 {
  axescoord  ly2 M
  framecoord 0 setgray ticthick setlinewidth 0 TIC neg RL stroke } bind def

%/drawxTic2 ( sx --- ) draw major tic mark on upper x-axis at sx
 /drawxTic2 {
  axescoord  ly2 M
  framecoord 0 setgray ticthick setlinewidth 0 Tic neg RL stroke } bind def

%/drawxtic2 ( sx --- ) draw minor tic mark on upper x-axis at sx
 /drawxtic2 {
  axescoord  ly2 M
  framecoord 0 setgray ticthick setlinewidth 0 tic neg RL stroke } bind def

%/drawY1 ( sy --- ) draw major grid line or tic mark at sy
 /drawY1 {
  dup dup ly drawY1x
  ifylabels 0 eq{
    axescoord ly lx1 exch moveto ylabel
  }{ pop pop} ifelse
} bind def

%/drawY1x ( sy --- ) branch for drawY1
 /drawY1x {
  drawyTic1 } def

%/drawy1 ( sy --- ) draw minor grid line or tic mark at sy
 /drawy1 {
  ly drawy1x } def

%/drawy1x ( sy --- ) branch for drawy1
 /drawy1x {
  drawytic1 } def

%/drawY2 ( sy --- ) draw major grid line or tic mark at sy
 /drawY2 {
  ly drawY2x } def

%/drawY2x ( sy --- ) branch for drawY2
 /drawY2x {
  drawyTic2 } def

%/drawy2 ( sy --- ) draw minor grid line or tic mark at sy
 /drawy2 {
  ly drawy2x } def

%/drawy2x ( sy --- ) branch for drawy2
 /drawy2x {
  drawytic2 } def

%/drawygrid ( sy --- ) draw grid line at sy
 /drawygrid {
  dup
  axescoord lx1 exch M
  framecoord fx 0 RL 0.003 setlinewidth
  dottedgrids 1 eq { [ 1 pixel 4 pixel ] 0 setdash } if
  colorgrids  1 eq { gridr gridg gridb setrgbcolor } if
  stroke
  dup drawyTIC1 drawyTIC2
  [] 0 setdash } bind def

%/drawyTIC1 ( sy --- ) draw major tic mark on left y-axis at sy
 /drawyTIC1 {
  axescoord  lx1 exch M
  framecoord 0 setgray ticthick setlinewidth TIC 0 RL stroke } bind def

%/drawyTic1 ( sy --- ) draw major tic mark on left y-axis at sy
 /drawyTic1 {
  axescoord  lx1 exch M
  framecoord 0 setgray ticthick setlinewidth Tic 0 RL stroke } bind def

%/drawytic1 ( sy --- ) draw minor tic mark on left y-axis at sy
 /drawytic1 {
  axescoord  lx1 exch M
  framecoord 0 setgray ticthick setlinewidth tic 0 RL stroke } bind def

%/drawyTIC2 ( sy --- ) draw major tic mark on right y-axis at sy
 /drawyTIC2 {
  axescoord  lx2 exch M
  framecoord 0 setgray ticthick setlinewidth TIC neg 0 RL stroke } bind def

%/drawyTic2 ( sy --- ) draw major tic mark on right y-axis at sy
 /drawyTic2 {
  axescoord  lx2 exch M
  framecoord 0 setgray ticthick setlinewidth Tic neg 0 RL stroke } bind def

%/drawytic2 ( sy --- ) draw minor tic mark on right y-axis at sy
 /drawytic2 {
  axescoord  lx2 exch M
  framecoord 0 setgray ticthick setlinewidth tic neg 0 RL stroke } bind def

%/endplot ( --- ) required at the end of every subplot:
%                 close out the current subplot
 /endplot {
  PlotDict begin
     /ylmax 0 store
     /zlmax 0 store
     clipped 0 ne { grestore 0 /clipped Store } if
  end
  grestore gsave 
} def

%/framecoord ( --- ) return to frame coordinate system (inches)
 /framecoord {
  pagecoord fx1 fy1 translate } bind def

%/fstroke ( --- ) execute "stroke" in the frame coordinate system
 /fstroke {
  framecoord stroke axescoord } bind def

%/Helvetica
 /Helvetica {
 /txtfontvar /Helvetica store } bind def

%/ifont
 /ifont  { /Helvetica   findfont ihgt scalefont setfont set0hgt } bind def

%/imageMatrix ( x1 y1 x2 y2 width height nbits --- ) Display an image
/imageMatrix
{ PlotDict begin
     /Nbits exch store
     /HSize exch store
     /WSize exch store
     syd 0 eq { ln } if /yyy2  exch store
     sxd 0 eq { ln } if /xxx2  exch store
     syd 0 eq { ln } if /yyy1  exch store
     sxd 0 eq { ln } if /xxx1  exch store
     axescoord
     xxx1 yyy1 translate
     xxx2 xxx1 sub yyy2 yyy1 sub scale
%    WSize HSize Nbits [ WSize 0 0 HSize 0 0 ]
     WSize HSize Nbits [ 0 HSize WSize 0 0 0 ]
     { currentfile picstr readhexstring pop }
     image
     drawframe
     drawaxes
  end
} def

%/initsymbol ( --- ) calculate parameters for drawing a polygon symbol
 /initsymbol {
  dbsym /symold Store
  dbsize /sizeold Store
  dbsyml /symlold Store
  dbsymf /symfold Store
  dbsym 3 ge {
  180 dbsym div /symalph Store
  dbsize symalph cos 1 add div /symrad Store
  dbsyml 0 ne { symlinethick symrad add /symrad Store } if
  symalph sin symrad mul 2 mul /symside Store } if } bind def

%/lastline ( sx sy --- ) "lineto", set line parameters and stroke path
 /lastline {
  lineto LS } bind def

%/lastptline ( sx sy --- ) same as drawptline & draw symbol at end point
 /lastptline {
  drawptline
  drawsymbol } bind def

%%/legbox  ( [[...][...]] x y --- ) Construct a legend box
 /legbox {
  PlotDict begin
     jx jy -1 setjustify
     pagecoord moveto
     t1font
     dup sizelegblock
     leghgt point /txthgt Store tfont
     hleg bmargin add /bysize Store
     wleg sleg 2 mul bmargin add add /bxsize Store
     bxsize bysize rblockmove
     gsave
        bxsize 0 rlineto
        0 bysize neg rlineto
        bxsize neg 0 rlineto
        closepath
        gsave
           1 setgray fill
        grestore
        boxthick setlinewidth 0 setgray stroke
     grestore
     0 adjust1 rmoveto
     0 bmargin 2 div neg rmoveto currentpoint
     bxsize 2 div 0 rmoveto 
     legtitle () ne{legtitle cwrite} if
     Leghgt point neg 1.5 mul add exch sleg 2 mul add exch moveto
     bmargin 2 div 0  rmoveto
     { aload pop
       lwrite setline
       currentpoint
          dbsize 1.5 mul neg
          (X) stringheight adjust1 sub 2 div rmoveto
          drawsymbol
       moveto
       0 legspace rmoveto currentpoint
       bxsize bmargin sub sleg 2 mul sub 0 
       dbthick 0 gt { rlineto LS } { rmoveto } ifelse
       moveto 0 legspace rmoveto
     } forall 
  end
} def

%/Leghgt ( --- x ) Legend character height
 /Leghgt {
  legtitle () ne {leghgt}{0}ifelse } def

%/legspace ( --- x ) extra vertical space for drawing a line in a legend
 /legspace {
  leghgt point 4 div dbthick 2 div add neg } def

%/lines { --- } draw lines only between points
 /lines {
 /DFexe { moveto } def
 /Dexe  { lineto } def
 /DLexe { lineto LS } def } def

%/linx ( --- ) set lx not to make log conversion (linear scale)
 /linx {
 /lx     {           } def
 /logxtest 0 store
 /xaxis1 { linxaxis1 } def
 /xaxis2 { linxaxis2 } def } def

%/linxaxis1 ( --- ) draw lower x-axis with grid lines or tic marks
 /linxaxis1 {
  newpath axescoord
  sx1 ly1 moveto sx2 ly1 lineto fstroke
  sx1 sxd sx2 sxd 2 div sub { dup dup
  drawX1
  nxtics 0 gt 
     { nxtics 2 mod 0 eq { dup sxd 2 div add drawxTIC1 } if
       sxd add sxd nxtics div exch { drawx1 } for 
     } 
     { pop pop }
     ifelse
  } for
  sx2 
  drawX1 fstroke } bind def

%/linxaxis2 ( --- ) draw upper x-axis with tic marks
 /linxaxis2 {
  newpath axescoord
  sx1 ly2 moveto sx2 ly2 lineto fstroke
  sx1 sxd sx2 sxd 2 div sub { dup dup 
  drawX2
  nxtics 0 gt
     { nxtics 2 mod 0 eq { dup sxd 2 div add drawxTIC2 } if
       sxd add sxd nxtics div exch { drawx2 } for 
     }
     { pop pop }
     ifelse
  } for
  sx2
  drawX2 fstroke } bind def

%/liny ( --- ) set ly not to make log conversion (linear scale)
 /liny {
 /ly { } def
 /logytest 0 store
 /yaxis1 { linyaxis1 } def
 /yaxis2 { linyaxis2 } def } def

%/linyaxis1 ( --- ) draw left y-axis with grid lines or tic marks
 /linyaxis1 {
  axescoord
  lx1 sy1 moveto lx1 sy2 lineto fstroke
  sy1 syd sy2 syd 2 div sub { dup dup 
  drawY1
  nytics 0 gt
     { nytics 2 mod 0 eq { dup syd 2 div add drawyTIC1 } if
       syd add syd nytics div exch { drawy1 } for 
     }
     { pop pop }
     ifelse
  } for
  sy2
  drawY1 fstroke } bind def

%/linyaxis2 ( --- ) draw right y-axis with tic marks
 /linyaxis2 {
  axescoord
  lx2 sy1 moveto lx2 sy2 lineto fstroke
  sy1 syd sy2 syd 2 div sub { dup dup 
  drawY2
  nytics 0 gt
     { nytics 2 mod 0 eq { dup syd 2 div add drawyTIC2 } if
       syd add syd nytics div exch { drawy2 } for 
     }
     { pop pop }
     ifelse
  } for
  sy2
  drawY2 fstroke } bind def

%/logx ( --- ) set lx to convert to log scale
 /logx {
 /logxtest 1 store
 /lx { ln } def
 /xaxis1 { logxaxis1 } def
 /xaxis2 { logxaxis2 } def
 } def

%/logxaxis1 ( --- ) draw x-axis with a log scale
 /logxaxis1 {
  axescoord
  lx1 ly1 moveto lx2 ly1 lineto fstroke
  /i 1 store
  sx1 { dup i mul i 1 eq {drawX1} {drawx1} ifelse
        /i i 1 add store
        i 10 eq { 10 mul /i 1 store } if
        dup sx2 0.999 mul gt { pop exit } if
  }loop
  sx2 drawX1 fstroke
  }bind def

%/logxaxis2 ( --- ) draw x-axis with a log scale
 /logxaxis2 {
  axescoord
  lx1 ly2 moveto lx2 ly2 lineto fstroke
  /i 1 store
  sx1 {
%      dup i mul i 1 eq {dup drawxTIC1 dup drawxTIC2 drawX2} {drawx2} ifelse
       dup i mul i 1 eq {drawX2} {drawx2} ifelse
       /i i 1 add store
       i 10 eq { 10 mul /i 1 store } if
       dup sx2 0.999 mul gt { pop exit } if
  }loop
  sx2 drawX2 fstroke
  }bind def

%/logy ( --- ) set ly to convert to log scale
 /logy {
 /logytest 1 store
 /ly { ln } def
 /yaxis1 { logyaxis1 } def
 /yaxis2 { logyaxis2 } def } def

%/logyaxis1 ( --- ) draw y-axis with a log scale
 /logyaxis1 {
  axescoord
  lx1 ly1 moveto lx1 ly2 lineto fstroke
  /i 1 store
  sy1 {
       dup i mul i 1 eq {drawY1} {drawy1} ifelse
       /i i 1 add store
       i 10 eq { 10 mul /i 1 store } if
       dup sy2 0.999 mul gt { pop exit } if
  }loop
  sy2 drawY1 fstroke
  }bind def

%/logyaxis2 ( --- ) draw y-axis with a log scale
 /logyaxis2 {
  axescoord
  lx2 ly1 moveto lx2 ly2 lineto fstroke
  /i 1 store
  sy1 {
       dup i mul i 1 eq {drawY2} {drawy2} ifelse
       /i i 1 add store
       i 10 eq { 10 mul /i 1 store } if
       dup sy2 0.999 mul gt { pop exit } if
  }loop
  sy2 drawY2 fstroke
  }bind def

%/LS { --- } line stroke
 /LS {
  gsave
     dbthick  setlinewidth
     dbdash   dash
     colorlines 1 eq { liner lineg lineb setrgbcolor }
                     { dbgray 0 lt{setfine}if
                       dbgray abs        setgray     }ifelse
     framecoord stroke axescoord
  grestore
  newpath} bind def

%/lwrite ( string --- ) write left justified at current point; move down
 /lwrite {
  write1 pop show moveto } def

%/lx ( --- ) optionally convert to log scale
 /lx { } def

%/lx1 ( --- sx1 )
 /lx1 {sx1 lx} def

%/lx2 ( --- sx2 )
 /lx2 {sx2 lx} def

%/ly ( --- ) optionally convert to log scale
 /ly { } def

%/ly1 ( --- sxy )
 /ly1 {sy1 ly} def

%/ly2 ( --- sy2 )
 /ly2 {sy2 ly} def

%/max ( x y --- z ) return the max of x & y
 /max { 1 index 1 index gt { pop } { exch pop } ifelse } def

%/modes   ( --- ) draw a symbol and line betwen points
 /modes {
  PlotDict begin
    /DFexe { newpath 2 copy pop 0 moveto lineto } def
    /Dexe  { lineto } def
    /DLexe { 2 copy lineto pop 0 lineto MS } def 
  end
} def

%/shapes   ( --- ) draw a symbol and line betwen points
 /shapes {
  PlotDict begin
    /DFexe { newpath moveto } def
    /Dexe  { lineto         } def
    /DLexe { lineto MS      } def 
  end
} def

%/MF { --- } line fill
 /MF {
  closepath
  gsave
     framecoord
     dbgray 0 lt{setfine}if
     dbgray abs setgray fill axescoord 
     0 setgray 
  grestore newpath } bind def

%/MFC { --- } line fill
 /MFC {
  closepath
  gsave
     framecoord
       dbgray 0 lt{setfine}if
       liner lineg lineb setrgbcolor fill
     axescoord
     0 setgray 
  grestore newpath } bind def

%/MS { --- } line stroke
 /MS {
  dbthick setlinewidth
  dbgray  setgray
  dbdash  dash
  closepath
% gsave 
     dbpolygray 0 lt{setfine}if
     dbpolygray abs setgray fill 
% grestore
%  framecoord stroke axescoord
  0 setgray } bind def

%/nfont
 /nfont  { /Times-Roman findfont nhgt scalefont setfont         } bind def

%/pagecoord ( --- ) return to page coordinate system (inches)
 /pagecoord {
  pagematrix setmatrix } bind def

%/pixel ( any --- any/300 ) convert # pixels to inches
 /pixel {
  300 div } bind def

%/points ( --- ) draw a symbol at each point
 /points {
 /DFexe { moveto symbol } def
 /Dexe  { moveto symbol } def
 /DLexe { moveto symbol } def } def

%/polygons { --- } draw lines only between points
 /polygons {
  PlotDict begin
    /DFexe { moveto } def
    /Dexe  { lineto } def
    /DLexe { lineto MF } def 
  end
} def

%/ptlines ( --- ) draw a symbol and line betwen points
 /ptlines {
  PlotDict begin
    /DFexe { moveto     } def
    /Dexe  { drawptline } def
    /DLexe { lastptline } def 
  end
} def

%/Q { --- } quadrilateral
 /Q {
  PlotDict begin
     axescoord
     newpath
%    dbthick setlinewidth
%    dbgray  setgray
%    dbdash  dash
     moveto lineto lineto lineto closepath
     gsave 1 setgray fill grestore stroke
  end
 } bind def

%/rblockmove  ( xsize ysize --- )  Move to start point for text block
/rblockmove {
 by mul exch
 bx mul exch
 rmoveto } def

%/reLand  ( --- ) Re-orient as a landscape page
/reLand {
 restore land } def

%/reLand180  ( --- ) Re-orient as a landscape page
/reLand180 {
 restore land180 } def

%/rePort  ( --- ) Re-orient as a portrait page
/rePort {
 restore port } def

%/rePort180  ( --- ) Re-orient as a portrait page
/rePort180 {
 restore port180 } def

%/RL ( sx sy --- ) "rlineto" rounded off to device coordinates
 /RL { transform round exch round exch itransform rlineto } def

%/RM ( sx sy --- ) "rmoveto" rounded off to device coordinates
 /RM { transform round exch round exch itransform rmoveto } def

%/Roman
 /Roman {
 /txtfontvar /Times-Roman store } bind def

%/set0hgt ( --- ) Get height of "0" for current font and size
 /set0hgt {
  (0) stringheight /0hgt Store } bind def

%%/setaxes ( sx1 sxd sx2 sy1 syd sy2 --- ) set axes parameters
 /setaxes {
  PlotDict begin
    /sy2 Store /syd Store /sy1 Store
    /sx2 Store /sxd Store /sx1 Store
     sxd 0 eq {logx} {linx} ifelse
     syd 0 eq {logy} {liny} ifelse  
  end
} def

%%/setfine set to a fine screen
  /setfine {
  PlotDict begin
    106 45 {dup mul exch dup mul add 1.0 exch sub} setscreen
  end
}bind def

%%/setframe ( fx1 fy1 fx fy fthick --- ) set parameters for subplot frame
 /setframe {
  PlotDict begin
    /fthick Store
    /fy Store /fx Store /fy1 Store /fx1 Store
     fx fx1 add /fx2 Store
     fy fy1 add /fy2 Store 
  end
} bind def

%%/setgrid ( gxmaj gymaj gxmin gymin --- ) set grid & tic parameters
 /setgrid {
  PlotDict begin
     dup abs /nytics Store
     dup 0 gt % gymin
          { pop {drawygrid} {pop}       } { 0 lt
          {     {drawytic1} {drawytic2} }
          {     {pop}       {pop}       }
          ifelse} ifelse
          /drawy2x exch def /drawy1x exch def

     dup abs /nxtics Store
     dup 0 gt % gxmin
          { pop {drawxgrid} {pop}       } { 0 lt
          {     {drawxtic1} {drawxtic2} }
          {     {pop}       {pop}       }
          ifelse} ifelse
          /drawx2x exch def /drawx1x exch def

     dup 0 gt % gymaj
          { pop {drawygrid} {pop}       } { 0 lt
          {     {drawyTic1} {drawyTic2} }
          {     {pop}       {pop}       }
          ifelse} ifelse
          /drawY2x exch def /drawY1x exch def

     dup 0 gt % gxmaj
          { pop {drawxgrid} {pop}       } { 0 lt
          {     {drawxTic1} {drawxTic2} }
          {     {pop}       {pop}       }
          ifelse} ifelse
          /drawX2x exch def /drawX1x exch def   
  end
}def

%%/setgridcolor ( red green blue --- )
%           set parameters for grid line color
 /setgridcolor {
  PlotDict begin
    /gridb Store
    /gridg Store
    /gridr Store
    gridr 0 eq
    gridg 0 eq and
    gridb 0 eq and
    { /colorgrids 0 store }
    { /colorgrids 1 store }ifelse
  end
 }def

%%/setline ( thick dash gray symbol size symfill --- )
%           set line parameters
 /setline {
  PlotDict begin
    cvi dup 10 mod  0 eq { 0 /dbsymf Store } { 1 /dbsymf Store } ifelse
            10 idiv 0 eq { 0 /dbsyml Store } { 1 /dbsyml Store } ifelse
    /dbsize   Store
    /dbsym    Store
    /dbgray   Store dbsymf 0 eq { dbgray /dbsymf Store } if
                    dbsyml 0 eq { dbgray /dbsyml Store } if
    /dbdash   Store
    /dbthick  Store
    lines
    dbthick 0 eq dbsym 0 ne and { points  } if
%   dbthick 0 ne dbsym 0 eq and { lines   } if
    dbthick 0 ne dbsym 0 ne and { ptlines } if
  end
 }def

%%/setlinecolor ( red green blue --- )
%           set parameters for line color
 /setlinecolor {
  PlotDict begin
    /lineb Store
    /lineg Store
    /liner Store
    liner 0 eq
    lineg 0 eq and
    lineb 0 eq and
    { /colorlines 0 store }
    { /colorlines 1 store }ifelse
  end
 }def

%%/setmargincolor ( red green blue --- )
%           set parameters for background color of margin around subplot area 
 /setmargincolor {
  PlotDict begin
    /marginb Store
    /marging Store
    /marginr Store
  end
 }def

%%/setplotcolor ( red green blue --- )
%           set parameters for background color of subplot aread 
 /setplotcolor {
  PlotDict begin
    /plotb Store
    /plotg Store
    /plotr Store
  end
 }def

%/settext  ( font-name height --- )
 /settext {
 /tfontvar Store /txthgt Store } def

%/settab  ( tab_space --- )
 /settab {
 /Tab Store } def

%/setxlabelsoff ( 0|1 --- )
 /setxlabelsoff {
  PlotDict begin
    /ifxlabels 1 store
  end } def

%/setxlabelson ( 0|1 --- )
 /setxlabelson {
  PlotDict begin
    /ifxlabels 0 store
  end } def

%/setylabelsoff ( 0|1 --- )
 /setylabelsoff {
  PlotDict begin
    /ifylabels 1 store
  end } def

%/setylabelson ( 0|1 --- )
 /setylabelson {
  PlotDict begin
    /ifylabels 0 store
  end } def

%/sizelegblock  ( [[ thick dash gray symbol fill (text)] [...]] --- x y)
 /sizelegblock {
%  legtitle () ne{
     legtitle stringwidth pop Leghgt mul
     (L) stringheight dup
     neg 1 point add Leghgt mul /adjust1 Store Leghgt mul 1.5 mul
%  }{0}ifelse
  adjust1 sub 0
  4 -1 roll
  false /legsym Store
  { aload pop
    7 1 roll setline
    stringwidth pop leghgt mul         4 -1 roll max
    leghgt point legspace 2 mul sub    4 -1 roll add
    dbsym 0 ne { dbsize } { 0 } ifelse 4 -1 roll max
  }forall
  /sleg Store
  /hleg Store
  /wleg Store
}def

%/split  ( N --- A B C D ... ) break up into component digits
 /split {
  dup 0 ne

     { { 10 dmod dbthick mul exch
       dup 0 eq { pop exit } if }loop }

     { pop }

  ifelse
  }def

%%/sticks ( --- ) at each point draw a line to the zero axis and a symbol
 /sticks {
 PlotDict begin
   /DFexe { 2 copy Dexe pop /xold Store } def
   /Dexe  { 1 index 0 M 2 copy L LS drawSymbol } def
   /DLexe { 2 copy Dexe pop 0 M xold 0 L LS } def
   /DLexe {        Dexe                     } def
 end
 }def

%/Store ( value key --- ) reverse order from "store"
 /Store {
  exch store } bind def

%/stringheight ( string --- height ) return height of bounding box
 /stringheight {
  gsave
  newpath 0 0 moveto false charpath 
%flattenpath 
pathbbox
  exch pop exch sub exch pop grestore } bind def

%/StringWidth ( txtsize string --- txtsize width height ) stringwidth with tabs
 /StringWidth {
  /TAB 0 store
  0 exch
  { (|) search not { exit } if
    exch pop
    stringwidth pop 3 index mul TAB max
    3 -1 roll add 
    TAB 0 eq { dup Tab1 max /Tab1 Store } if
    exch
    /TAB Tab store
  } loop
  stringwidth pop 2 index mul Tab max
add 1 index div 0 } bind def

%/swap2 ( a b c d --- c d a b ) swap 2 pairs of items on the stack
 /swap2 {
  4 2 roll } bind def

%/symbol ( --- ) draw a circle or polygon symbol at the current location
 /symbol {
  gsave
     liner lineg lineb setrgbcolor
     [] 0 setdash
     dbsym  symold  ne 
     dbsize sizeold ne or 
     dbsyml symlold ne or
     dbsymf symfold ne or { initsymbol } if
     framecoord
     symlinethick setlinewidth
     dbsym 3 ge

        { symalph 90 sub dup rotate
          symrad 0 rmoveto
          neg rotate
          2 1 dbsym { pop
             symalph 2 mul rotate
             symside 0 rlineto } for }

        { currentpoint newpath
          dbsize 2 div 
          dbsyml 0 ne { dbthick add } if
          0 360 arc }  ifelse

     closepath

     gsave

     colorlines 1 eq { dbsymf 1 eq{ dbsymf setgray                }
                                  { liner lineg lineb setrgbcolor }ifelse }
                     { dbsymf setgray                                     }ifelse

%                     { dbgray 0 lt{setfine}if
%                       dbgray abs        setgray     }ifelse

     fill grestore
     colorlines 1 ne{ dbsyml setgray }if
     stroke
  grestore } bind def

%/t1font
 /tlfont { /Times-Roman findfont thgt scalefont setfont         } bind def

%%/title ( string --- ) draw subplot title
 /title {
  PlotDict begin
  gsave
     framecoord tlfont
     dup stringwidth pop
     2 div neg fx 2 div add
     tspace fy add moveto show
  grestore 
  end
} bind def

%%/title3d ( x string --- ) draw subplot title
 /title3d {
  PlotDict begin
  axescoord tlfont
     exch 0 moveto
  gsave
     framecoord
     dup stringwidth pop
     2 div neg tspace fy add rmoveto show
  grestore 
  end
} bind def

%/unclip ( --- ) discontinue clipping outside current subplot
%                restore to environment at time "clip" was called
 /unclip {
  PlotDict begin
     clipped 0 ne
     { 0 /clipped Store grestore } if 
  end
} def

%/write1 ( string --- xloc yloc string string )
 /write1 { 0 txthgt neg rmoveto currentpoint 3 -1 roll dup } def

%/xaxis1 ( --- ) draw the lower x-axis in linear or log scale
 /xaxis1 {
  linxaxis1 } def

%/xaxis2 ( --- ) draw the upper x-axis in linear or log scale
 /xaxis2 {
  linxaxis2 } def

%/XL ( xloc xshow --- ) draw a label below x-axis at spec. point
 /XL {
  PlotDict begin
     axescoord ifont
     exch 0 moveto
     framecoord
     str cvs dup stringwidth pop
     2 div neg ihgt neg xispace sub rmoveto show
  end
  } bind def

%/xlabel ( --- ) draw a label below current point on the x-axis
 /xlabel {
    framecoord
       logxtest 0 eq {
          dup abs 0.00001 lt { pop 0 } if
       } if
       str cvs dup stringwidth pop
       2 div neg ihgt neg xispace sub rmoveto 
       ifxlabels 0 eq{ show }{ pop }ifelse
    axescoord
 } bind def

%/xlabels ( --- ) draw all labels below x-axis
 /xlabels {
  axescoord
  sx1 sxd sx2 sxd 2 div add { dup sy1 moveto xlabel } for } bind def

%%/xname ( string --- ) draw x-axis title
 /xname {
  PlotDict begin
     framecoord nfont
     dup stringwidth pop
     2 div neg fx 2 div add xnspace neg
     ifxlabels 0 eq{ nhgt sub }if
     moveto show 
  end
} bind def

%%/xname3d ( x string --- ) draw x-axis title
 /xname3d {
  PlotDict begin
     axescoord nfont
     exch 0 moveto
     framecoord
     dup stringwidth pop
     2 div neg xnspace neg nhgt sub rmoveto show 
  end
} bind def

%/yaxis1 ( --- ) draw the left y-axis in linear or log scale
 /yaxis1 {
  linyaxis1 } def

%/yaxis2 ( --- ) draw the right y-axis in linear or log scale
 /yaxis2 {
  linyaxis2 } def

%/YL ( xloc yloc yshow --- ) draw a label left of y-axis at spec. point
 /YL { 
  PlotDict begin
     axescoord ifont
     3 1 roll moveto
     framecoord
     str cvs dup stringwidth pop
     dup ylmax gt { dup /ylmax Store } if
     neg yispace sub 0hgt 2 div neg rmoveto show
  end
  } bind def

%/ylabel ( --- ) draw a label left of current point on the y-axis
 /ylabel {
    framecoord
       logytest 0 eq {
          dup abs 0.00001 lt { pop 0 } if
       } if
       str cvs dup stringwidth pop
       dup ylmax gt { dup /ylmax Store } if
       neg yispace sub 0hgt 2 div neg rmoveto
       ifylabels 0 eq{ show }{ pop }ifelse
    axescoord
 } bind def

%/ylabels ( --- ) draw all labels left of the y-axis
 /ylabels {
  axescoord
  sy1 syd sy2 syd 2 div add { dup sx1 exch moveto ylabel } for } bind def

%%/yname ( string --- ) draw y-axis title
 /yname {
  PlotDict begin
     framecoord nfont 90 rotate
     dup stringwidth pop
     2 div neg fy 2 div add
     ynspace ylmax add moveto show 
  end
} bind def

%/dbug { dup str cvs tfont show } def

%%/yname3d ( x y angle string --- ) draw y-axis title for a 3d plot
 /yname3d {
  PlotDict begin
     axescoord nfont
     4 2 roll moveto
     framecoord exch neg rotate
     dup stringwidth pop
     0hgt ylmax add ynspace3d add neg exch
     2 div neg exch rmoveto show 
  end
} bind def

%/ZL ( yloc yshow --- ) draw a label left of y-axis at spec. point
 /ZL { 
  PlotDict begin
     axescoord ifont
     exch 0 exch moveto
     framecoord
     str cvs dup stringwidth pop
     dup zlmax gt { dup /zlmax Store } if
     neg yispace sub 0hgt 2 div neg rmoveto show
  end
  } bind def

%%/zname3d ( y string --- ) draw z-axis title for a 3d plot
 /zname3d {
  PlotDict begin
     axescoord nfont
     exch 0 exch moveto
     framecoord 90 rotate
     dup stringwidth pop
     2 div neg zlmax ynspace add rmoveto show 
  end
} bind def

end

1 setlinejoin

% ----------------- Global Definitions ---------------------

/endpage        PlotDict begin /endpage        load end def
/clipframe      PlotDict begin /clipframe      load end def
/colorImage     PlotDict begin /colorImage     load end def
/colorlegbox    PlotDict begin /colorlegbox    load end def
/cpolygons      PlotDict begin /cpolygons      load end def
/D              PlotDict begin /D              load end def
/DF             PlotDict begin /DF             load end def
/DL             PlotDict begin /DL             load end def
/drawaxes       PlotDict begin /drawaxes       load end def
/drawBlank      PlotDict begin /drawBlank      load end def
/drawframe      PlotDict begin /drawframe      load end def
/drawFrame      PlotDict begin /drawFrame      load end def
/drawPoly       PlotDict begin /drawPoly       load end def
/drawxaxis      PlotDict begin /drawxaxis      load end def
/endplot        PlotDict begin /endplot        load end def
/imageMatrix    PlotDict begin /imageMatrix    load end def
/ld             PlotDict begin /L              load end def
/legbox         PlotDict begin /legbox         load end def
/md             PlotDict begin /M              load end def
/modes          PlotDict begin /modes          load end def
/pagecoord      PlotDict begin /pagecoord      load end def
/polygons       PlotDict begin /polygons       load end def
/ptlines        PlotDict begin /ptlines        load end def
/Q              PlotDict begin /Q              load end def
/reLand         PlotDict begin /reLand         load end def
/reLand180      PlotDict begin /reLand180      load end def
/rePort         PlotDict begin /rePort         load end def
/rePort180      PlotDict begin /rePort180      load end def
/setaxes        PlotDict begin /setaxes        load end def
/setframe       PlotDict begin /setframe       load end def
/setgrid        PlotDict begin /setgrid        load end def
/setgridcolor   PlotDict begin /setgridcolor   load end def
/setline        PlotDict begin /setline        load end def
/setlinecolor   PlotDict begin /setlinecolor   load end def
/setmargincolor PlotDict begin /setmargincolor load end def
/setplotcolor   PlotDict begin /setplotcolor   load end def
/setxlabelsoff  PlotDict begin /setxlabelsoff  load end def
/setxlabelson   PlotDict begin /setxlabelson   load end def
/setylabelsoff  PlotDict begin /setylabelsoff  load end def
/setylabelson   PlotDict begin /setylabelson   load end def
/shapes         PlotDict begin /shapes         load end def
/sticks         PlotDict begin /sticks         load end def
/title          PlotDict begin /title          load end def
/title3d        PlotDict begin /title3d        load end def
/unclip         PlotDict begin /unclip         load end def
/xname          PlotDict begin /xname          load end def
/xname3d        PlotDict begin /xname3d        load end def
/yname          PlotDict begin /yname          load end def
/yname3d        PlotDict begin /yname3d        load end def
/zname3d        PlotDict begin /zname3d        load end def
/XL             PlotDict begin /XL             load end def
/YL             PlotDict begin /YL             load end def
/ZL             PlotDict begin /ZL             load end def

