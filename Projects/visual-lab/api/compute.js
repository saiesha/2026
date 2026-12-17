const clean=(v,n=500)=>typeof v==="string"?v.trim().slice(0,n):"";
module.exports=async function(req,res){
 res.setHeader("Cache-Control","no-store");
 if(req.method!=="POST"){res.setHeader("Allow","POST");return res.status(405).json({error:"Method not allowed"});}
 let b=req.body;if(typeof b==="string"){try{b=JSON.parse(b)}catch{return res.status(400).json({error:"Invalid JSON"});}}
 const expression=clean(b?.expression,500),operation=clean(b?.operation,24);
 if(operation!=="wolfram")return res.status(400).json({error:"Use the browser-side symbolic engine for local operations."});
 if(!expression)return res.status(400).json({error:"Enter a mathematical expression."});
 const appid=process.env.WOLFRAM_APP_ID;if(!appid)return res.status(503).json({error:"Wolfram|Alpha is not connected yet. Add WOLFRAM_APP_ID in Vercel environment settings; local symbolic math is available without it."});
 try{const url="https://api.wolframalpha.com/v2/query?input="+encodeURIComponent(expression)+"&output=json&format=plaintext&appid="+encodeURIComponent(appid);const wr=await fetch(url);if(!wr.ok)return res.status(502).json({error:"Wolfram|Alpha request failed."});const wj=await wr.json();if(!wj.queryresult?.success)return res.status(422).json({error:"Wolfram|Alpha could not interpret this query."});const pods=(wj.queryresult.pods||[]).map(p=>({title:p.title,text:(p.subpods||[]).map(s=>s.plaintext).filter(Boolean).join("\n")})).filter(p=>p.text);return res.status(200).json({operation,expression,result:pods.map(p=>p.title+"\n"+p.text).join("\n\n").slice(0,8000),engine:"Wolfram|Alpha API",note:"Results returned by Wolfram|Alpha. Review assumptions and interpretation; not every topic is available through every API tier."});}catch{return res.status(502).json({error:"Could not reach Wolfram|Alpha."});}
};