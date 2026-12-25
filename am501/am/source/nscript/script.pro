%!
/hgt           9 def
/margin        4 def
/pagewidth   504 def
/height      720 def
/npage         1 def
/ipage         0 def
/gutter        4 def

/p  {Cr show currentpoint exch pop left exch moveto 0 hgt neg rmoveto} bind def
/M  {transform round exch round exch itransform moveto               } bind def
/L  {transform round exch round exch itransform lineto               } bind def
/RL {transform round exch round exch itransform rlineto              } bind def

/offset  {width gutter add} def
/setwidth{/width pagewidth npage 1 sub gutter mul sub npage div def} def

/port {/xo         72 def
       /yo        736 def
       /x1         xo def
       /x2        576 def
       /pagewidth 504 def
       /height    700 def setwidth
       npage 1 gt
       { /base yo margin add def
         x1 base M x2 base L 0 setlinewidth stroke
       }{/base yo def}ifelse
 }bind def

/land {/xo         36 def
       /yo        520 def
       /x1         xo def
       /x2        756 def
       /pagewidth 720 def
       /height    484 def setwidth
       612 0 translate 90 rotate
       npage 1 gt
       { /base yo margin add def
         x1 base M x2 base L 0 setlinewidth stroke
       }{/base yo def}ifelse
 } bind def

/page{
  /x1 xo offset ipage mul add def
  x1        yo         M
  width     0          RL
  0         height neg RL
  width neg 0          RL
  closepath .7 setlinewidth
  gsave stroke grestore

  /left x1 margin add def

  left yo hgt sub margin sub moveto
} def

/endpage{
  /ipage ipage 1 add npage mod def
  grestore
  ipage 0 eq { showpage restore }if
}def

/Pageno    { x2 base margin add moveto
             CRh dup stringwidth pop
             neg margin sub 0 rmoveto show } def
/Time      { Crh show hgt base rmoveto     } def
/Filename  { left base margin add moveto CRh show hgt 0 rmoveto } def

/Firstline { 
   left yo hgt sub margin sub moveto 
   gsave clip
} def

/setFont{ hgt scalefont setfont} def
/setSize{ /hgt exch def        } def

/CRFont /Courier-Bold findfont def
/CrFont /Courier      findfont def

/Cr  {CrFont              setFont} def
/CRh {CRFont 10 scalefont setfont} def
/Crh {CrFont 10 scalefont setfont} def

 
