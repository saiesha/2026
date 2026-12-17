const cache=new Map();const clean=(v,n=180)=>typeof v==="string"?v.trim().slice(0,n):"";
module.exports=async function(req,res){
 res.setHeader("Cache-Control","public, s-maxage=900, stale-while-revalidate=3600");
 if(req.method!=="GET"){res.setHeader("Allow","GET");return res.status(405).json({error:"Method not allowed"});}
 const q=clean(req.query?.q);if(q.length<3)return res.status(400).json({error:"Enter at least three characters to search scholarly works."});
 const key=q.toLowerCase(),cached=cache.get(key);if(cached&&Date.now()-cached.time<900000)return res.status(200).json(cached.value);
 try{
  const url="https://api.crossref.org/works?query="+encodeURIComponent(q)+"&rows=10&select=DOI,title,author,published,published-print,published-online,container-title,publisher,type,URL,is-referenced-by-count";
  const r=await fetch(url,{headers:{"User-Agent":"VisualLab/0.3 (scholarly metadata discovery; https://github.com/saiesha/2026)","Accept":"application/json"}});if(!r.ok)throw Error("Crossref is temporarily unavailable.");
  const data=await r.json();const items=(data.message?.items||[]).map(w=>({title:w.title?.[0]||"Untitled work",doi:w.DOI||"",url:w.URL|| (w.DOI?"https://doi.org/"+w.DOI:""),authors:(w.author||[]).slice(0,5).map(a=>[a.given,a.family].filter(Boolean).join(" ")).join(", "),year:w.published?.["date-parts"]?.[0]?.[0]||w["published-print"]?.["date-parts"]?.[0]?.[0]||w["published-online"]?.["date-parts"]?.[0]?.[0]||null,journal:w["container-title"]?.[0]||"",publisher:w.publisher||"",type:w.type||"",citations:w["is-referenced-by-count"]??null}));
  const out={query:q,items,source:"Crossref REST API",note:"Bibliographic metadata deposited by publishers and trusted sources. A DOI record does not imply that full text is open access or that the paper's claims are validated."};cache.set(key,{time:Date.now(),value:out});if(cache.size>60)cache.delete(cache.keys().next().value);return res.status(200).json(out);
 }catch(e){return res.status(502).json({error:String(e.message||"Paper search unavailable.").slice(0,220)});}
};