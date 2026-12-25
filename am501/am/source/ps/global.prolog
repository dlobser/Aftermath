%!

%%----- Set by "setbox"
/UserDict 500 dict def UserDict begin
/bmargin       .125 2 mul       store % Margin around text in text box
/boxthick      .02              store % Line thicknes of text box frame

/h? true  def
/w? false def

%/blockval  ( x --- y )  adjust (-1 0 1) text block notation
 /blockval {
  1 add 2 div } def

/clipped        0     store % State of clipping outside subplot

%/endpage ( --- ) required at the end of every page (remember to
%                 close out the subplot with endplot):
%                 close out the current page and print
 /endpage {
  clipped 0 ne { grestore 0 /clipped Store } if
  grestore showpage restore 
} def

/hgt 1 def
/h { 
  /hgt Store 
  txtfontvar hgt 72 div scalefont setfont 
} def

%/inches ( --- ) use only at startup.  Subsequent actions in inches
 /inches
  { 72 72 scale } bind def

%/land ( --- ) LAND or PORT are required at the start of every page
%              landscape mode -  11x8.5 inches (horizontal format)
 /land { save inches 8.5 0.0 translate 90 rotate setpage gsave } def

%/land180 ( --- ) LAND or PORT are required at the start of every page
%              landscape mode -  11x8.5 inches (horizontal format)
 /land180 { save inches 0.0 11.0 translate -90 rotate setpage gsave } def

%/Ld ( sx sy --- ) "lineto" rounded off to device coordinates
 /Ld { transform round exch round exch itransform lineto } def

%/Md ( sx sy --- ) "moveto" rounded off to device coordinates
 /Md { transform round exch round exch itransform moveto } def

%/max ( x y --- z ) return the max of x & y
 /max { 1 index 1 index gt { pop } { exch pop } ifelse } def

%/point
 /point { 72 div } def

%/port ( --- ) LAND or PORT are required at the start of every page
%              portrait mode -  8.5x11 inches (vertical format)
 /port { save inches setpage gsave } def

%/port180 ( --- ) LAND or PORT are required at the start of every page
%              landscape mode -  11x8.5 inches (horizontal format)
 /port180 { save inches 8.5 11.0 translate 180 rotate setpage gsave } def

/Store    { exch store   } def

/setAngle { UserDict begin /Angle Store end } def 0 setAngle

%%/setbox ( bmargin boxthick --- )
 /setbox {
 dup /boxthick Store TableDict begin /Tfthick Store end
 dup /bmargin  Store TableDict begin /Tborder Store end } def

%%/setjustify  ( jx jy jj --- )  jx & jy identify point in text block
 /setjustify {
  /jj Store
  /jy Store
  /jx Store
  jj -1 max /jj Store
  jj blockval 
  jx blockval sub /bx Store
  jy neg blockval /by Store
  jj 0 lt { /Just { L cvx exec } def } if
  jj 0 eq { /Just { C cvx exec } def } if
  jj 0 gt { /Just { R cvx exec } def } if
} def
0 0 0 setjustify

%/setpage ( --- ) save initial transformation matrix (in inches)
 /setpage {
  matrix currentmatrix /pagematrix Store 
} bind def

 /txtfontvar /Times-Roman findfont store  % Font for text block

%/t1font  ( --- ) set current font for calculations
 /t1font {
  txtfontvar 1 point scalefont setfont } def

%/tfont  ( --- ) set current font for the text block
 /tfont {
  txtfontvar txthgt scalefont setfont } def

/setFont{ 
  /txtfontvar Store
  txtfontvar hgt 72 div scalefont setfont 
} def

/ArFont /AvantGarde-Book findfont              def /Ar { ArFont setFont} def
/AiFont /AvantGarde-BookOblique findfont       def /Ai { AiFont setFont} def    
/ARFont /AvantGarde-Demi findfont              def /AR { ARFont setFont} def    
/AIFont /AvantGarde-DemiOblique findfont       def /AI { AIFont setFont} def    
/BRFont /Bookman-Demi findfont                 def /Br { BrFont setFont} def
/BIFont /Bookman-DemiItalic findfont           def /Bi { BiFont setFont} def    
/BrFont /Bookman-Light findfont                def /BR { BRFont setFont} def    
/BiFont /Bookman-LightItalic findfont          def /BI { BIFont setFont} def    
/CrFont /Courier findfont                      def /Cr { CrFont setFont} def    
/CiFont /Courier-Oblique findfont              def /Ci { CiFont setFont} def    
/CRFont /Courier-Bold findfont                 def /CR { CRFont setFont} def
/CIFont /Courier-BoldOblique findfont          def /CI { CIFont setFont} def    
/HRFont /Helvetica-Bold findfont               def /Hr { HrFont setFont} def
/HIFont /Helvetica-BoldOblique findfont        def /Hi { HiFont setFont} def    
/HiFont /Helvetica-Oblique findfont            def /HR { HRFont setFont} def
/HrFont /Helvetica findfont                    def /HI { HIFont setFont} def
/hRFont /Helvetica-Narrow-Bold findfont        def /hr { hrFont setFont} def
/hIFont /Helvetica-Narrow-BoldOblique findfont def /hi { hiFont setFont} def
/hiFont /Helvetica-Narrow-Oblique findfont     def /hR { hRFont setFont} def
/hrFont /Helvetica-Narrow findfont             def /hI { hIFont setFont} def
/NRFont /NewCenturySchlbk-Bold findfont        def /Nr { NrFont setFont} def
/NIFont /NewCenturySchlbk-BoldItalic findfont  def /Ni { NiFont setFont} def
/NiFont /NewCenturySchlbk-Italic findfont      def /NR { NRFont setFont} def
/NrFont /NewCenturySchlbk-Roman findfont       def /NI { NIFont setFont} def
/PRFont /Palatino-Bold findfont                def /Pr { PrFont setFont} def
/PIFont /Palatino-BoldItalic findfont          def /Pi { PiFont setFont} def
/PiFont /Palatino-Italic findfont              def /PR { PRFont setFont} def
/PrFont /Palatino-Roman findfont               def /PI { PIFont setFont} def
/SrFont /Symbol findfont                       def /Sr { SrFont setFont} def
/TRFont /Times-Bold findfont                   def /Tr { TrFont setFont} def
/TIFont /Times-BoldItalic findfont             def /Ti { TiFont setFont} def
/TiFont /Times-Italic findfont                 def /TR { TRFont setFont} def
/TrFont /Times-Roman findfont                  def /TI { TIFont setFont} def
/ZiFont /ZapfChancery-MediumItalic findfont    def /Zi { ZiFont setFont} def
/ZrFont /ZapfDingbats findfont                 def /Zr { ZrFont setFont} def
