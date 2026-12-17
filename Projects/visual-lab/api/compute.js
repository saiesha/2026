const nerdamer = require("nerdamer/all");
const clean=(v,n=500)=>typeof v==="string"?v.trim().slice(0,n):"";
module.exports=async function(req,res){
 res.setHeader("Cache-Control","no-store");
 if(req.method!=="POST"){res.setHeader("Allow","POST");return res.status(405).json({error:"Method not allowed"});}
 let b=req.body;if(typeof b==="string"){try{b=JSON.parse(b)}catch{return res.status(400).json({error:"Invalid JSON"});}}
 const expression=clean(b?.expression,500),variable=clean(b?.variable,12)||"x",operation=clean(b?.operation,24)||"evaluate";
 if(!expression)return res.status(400).json({error:"Enter a mathematical expression."});
 if(!/^[a-zA-Z][a-zA-Z0-9_]*$/.test(variable))return res.status(400).json({error:"Variable must be a simple identifier."});
 try{
  let result;
  if(operation==="wolfram"){
   const appid=process.env.WOLFRAM_APP_ID;
   if(!appid)return res.status(503).json({error:"Wolfram|Alpha is not connected yet. Add WOLFRAM_APP_ID in Vercel environment settings; the local symbolic engine remains available."});
   const url="https://api.wolframalpha.com/v2/query?input="+encodeURIComponent(expression)+"&output=json&format=plaintext&appid="+encodeURIComponent(appid);
   const wr=await fetch(url);if(!wr.ok)return res.status(502).json({error:"Wolfram|Alpha request failed."});
   const wj=await wr.json();if(!wj.queryresult?.success)return res.status(422).json({error:"Wolfram|Alpha could not interpret this query."});
   const pods=(wj.queryresult.pods||[]).map(p=>({title:p.title,text:(p.subpods||[]).map(s=>s.plaintext).filter(Boolean).join("\\n")})).filter(p=>p.text);
   return res.status(200).json({operation,expression,result:pods.map(p=>p.title+"\\n"+p.text).join("\\n\\n").slice(0,8000),engine:"Wolfram|Alpha API",note:"Results returned by Wolfram|Alpha. Review assumptions and interpretation; not every topic is available through every API tier."});
  }
  switch(operation){
   case "evaluate": result=nerdamer(expression).evaluate().text();break;
   case "simplify": result=nerdamer(expression).simplify().toString();break;
   case "factor": result=nerdamer.factor(expression).toString();break;
   case "expand": result=nerdamer.expand(expression).toString();break;
   case "differentiate": result=nerdamer.diff(expression,variable).toString();break;
   case "integrate": result=nerdamer.integrate(expression,variable).toString()+" + C";break;
   case "solve": result=JSON.stringify(nerdamer.solve(expression,variable));break;
   default:return res.status(400).json({error:"Unsupported operation."});
  }
  if(typeof result!=="string"||result.length>5000)throw Error("Result is too large to display.");
  return res.status(200).json({operation,expression,variable,result,engine:"Nerdamer symbolic mathematics",note:operation==="integrate"?"Indefinite integral; the constant of integration is shown explicitly.":operation==="solve"?"Solutions are returned by the symbolic solver; check domain restrictions and extraneous roots.":"Symbolic result. Numerical approximations and assumptions may differ by domain."});
 }catch(e){return res.status(422).json({error:"Could not compute this expression: "+String(e.message||e).slice(0,220)});}
};