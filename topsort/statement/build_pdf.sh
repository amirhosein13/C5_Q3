#!/bin/bash
# Builds statement PDFs (English + Persian) from the markdown sources using pandoc + headless Chromium.
set -e
cd "$(dirname "$0")"
pandoc index.md -s --mathml --metadata title="Cyclic Topsort" --css pdf.css -o en.html
pandoc index-fa.md -s --mathml --metadata title="Cyclic Topsort" --css pdf.css -V dir=rtl -V lang=fa -o fa.html
sed -i 's/<body>/<body class="rtl">/' fa.html
sed -i 's#<header id="title-block-header">#<header id="title-block-header" style="display:none">#' en.html fa.html
node -e '
const {chromium}=require("playwright");
(async()=>{const b=await chromium.launch();const p=await b.newPage();
for(const [h,o] of [["en.html","statement-en.pdf"],["fa.html","statement-fa.pdf"]]){
 await p.goto("file://"+process.cwd()+"/"+h);await p.waitForTimeout(300);
 await p.pdf({path:o,format:"A4",printBackground:true,displayHeaderFooter:true,headerTemplate:"<span></span>",
  footerTemplate:"<div style=\"font-size:8px;width:100%;text-align:center\">Cyclic Topsort — <span class=pageNumber></span>/<span class=totalPages></span></div>",
  margin:{top:"16mm",bottom:"18mm",left:"16mm",right:"16mm"}});}
await b.close();})();'
rm -f en.html fa.html
echo built statement-en.pdf statement-fa.pdf
