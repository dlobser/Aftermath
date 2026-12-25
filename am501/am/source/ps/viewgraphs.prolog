%!
%----- Code for viewgraphs -----

/ViewgraphDict 100 dict def ViewgraphDict begin

/vtab           0.25  store % view graph tab
/AddWidth       4     store % addition to interword spacing
/BullChar     (\267)  store % character used for bullets

/T {
 ViewgraphDict begin
    moveto AddWidth 72 div 0 32 4 -1 roll widthshow 
 end
} def

/Bullet {
 ViewgraphDict begin
    2 copy moveto vtab neg 0 rmoveto BullChar show 
 end
} def

/Mlogo {
 gsave 1 72 div dup scale
 -180   0 rmoveto
  180   0 rlineto 0  21 rlineto
 -180   0 rlineto 0 -21 rlineto
  gsave fill grestore 5 7 rmoveto 1 setgray
 /Helvetica-BoldOblique findfont
 [ 18 0 0 9 0 0 ] makefont setfont
 (MARTIN MARIETTA) show grestore 
} def

/Mtitle {
 gsave
   1 72 div dup scale
   -180 -14 rmoveto
   /Helvetica findfont 10 scalefont setfont show 
 grestore 
} def

/startvgplt {
   /endpage {
     PlotDict begin
        clipped 0 ne { grestore 0 /clipped Store } if
     end
     grestore restore
   } def

   gsave 72 72 scale 8.5 0.0 translate 90 rotate newpath
   translate
   3 index 3 index moveto
   3 index 1 index lineto
   1 index 1 index lineto
   1 index 3 index lineto
   pop pop pop pop
   closepath clip newpath
   -90 rotate -8.5 0.0 translate 1 72 div dup scale
} def

/endvgplt { 
 grestore 
 /endpage {
   PlotDict begin
      clipped 0 ne { grestore 0 /clipped Store } if
   end
   grestore showpage
   restore
 } def
} def

/setbullet {
 ViewgraphDict begin
   /BullChar Store
 end
} def

/startvg {
 ViewgraphDict begin
    save gsave 72 72 scale 8.5 0.0 translate 90 rotate setpage
    0.  0. 11. 8.5 0.      setframe
    0. 11. 11. 0.  8.5 8.5 setaxes
    0 0 0 0 0 0            setline
 end
} def

end

/setbullet   ViewgraphDict begin /setbullet   load end def
/startvg     ViewgraphDict begin /startvg     load end def
/startvgplt  ViewgraphDict begin /startvgplt  load end def
/endvgplt    ViewgraphDict begin /endvgplt    load end def
/T           ViewgraphDict begin /T           load end def
/Bullet      ViewgraphDict begin /Bullet      load end def
/Mlogo       ViewgraphDict begin /Mlogo       load end def
/Mtitle      ViewgraphDict begin /Mtitle      load end def

