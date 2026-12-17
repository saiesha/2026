const cache=new Map();const MAX=80,TTL=10*60*1000;
function getCache(k){const v=cache.get(k);if(!v)return null;if(Date.now()-v.time>TTL){cache.delete(k);return null;}return v.value}
function putCache(k,v){cache.set(k,{time:Date.now(),value:v});if(cache.size>MAX)cache.delete(cache.keys().next().value)}
module.exports=async function(req,res){
 res.setHeader("Cache-Control","public, s-maxage=600, stale-while-revalidate=3600");
 if(req.method!=="GET"){res.setHeader("Allow","GET");return res.status(405).json({error:"Method not allowed"});}
 const q=String(req.query?.q||"").trim().slice(0,140);if(q.length<2)return res.status(400).json({error:"Search for a topic using at least two characters."});
 const key=q.toLowerCase(),cached=getCache(key);if(cached)return res.status(200).json(cached);
 const headers={"User-Agent":"VisualLab/0.3 (educational mathematics and science explorer; https://github.com/saiesha/2026)","Api-User-Agent":"VisualLab/0.3 (educational mathematics and science explorer; https://github.com/saiesha/2026)","Accept":"application/json"};
 try{
  const searchUrl="https://en.wikipedia.org/w/api.php?action=query&list=search&srsearch="+encodeURIComponent(q)+"&srlimit=8&format=json&origin=*";
  const sr=await fetch(searchUrl,{headers});if(!sr.ok)throw Error("Wikipedia search is temporarily unavailable.");const sj=await sr.json();
  const results=(sj.query?.search||[]).map(x=>({title:x.title,snippet:String(x.snippet||"").replace(/<[^>]*>/g,""),url:"https://en.wikipedia.org/wiki/"+encodeURIComponent(x.title.replace(/ /g,"_"))}));
  const out={query:q,results,source:{name:"Wikipedia",url:"https://en.wikipedia.org",license:"Wikipedia text is generally available under CC BY-SA; individual files may have separate terms.",attribution:"Article title, contributors and license information should be retained when reusing article text."}};
  if(results.length){const title=results[0].title;const pageUrl="https://en.wikipedia.org/w/api.php?action=query&prop=extracts|info|links&plnamespace=0&pllimit=18&explaintext=1&exintro=1&inprop=url&titles="+encodeURIComponent(title)+"&format=json&origin=*";const pr=await fetch(pageUrl,{headers});if(pr.ok){const pj=await pr.json(),page=Object.values(pj.query?.pages||{})[0];if(page){out.featured={title:page.title,extract:String(page.extract||"").slice(0,6500),url:page.fullurl||results[0].url};out.related=(page.links||[]).map(x=>x.title).filter(Boolean).slice(0,18);}}}
  putCache(key,out);return res.status(200).json(out);
 }catch(e){return res.status(502).json({error:String(e.message||"Knowledge source unavailable.").slice(0,220)});}
};