const LAMA=7, DENDA=1000, MAKS=3;
const DAY=86400000, today=()=>Math.floor(Date.now()/DAY);
let buku=[],anggota=[],pinjam=[];
// Komunikasi dengan backend C++ (server.cpp)
async function api(m,u,b){
 try{const r=await fetch(u,{method:m,headers:{"Content-Type":"application/json"},body:b?JSON.stringify(b):undefined});return await r.json()}
 catch(e){return{ok:false,pesan:"Server tidak terhubung. Jalankan ./server dulu."}}}
async function muat(){const r=await api("GET","/api/data");
 if(r.buku){buku=r.buku;anggota=r.anggota;pinjam=r.pinjam}else toast(r.pesan);render()}
async function aksi(m,u,b){const r=await api(m,u,b);toast(r.pesan);await muat();return r}
let view="dash", q="", edit=null;
const $=s=>document.querySelector(s);
const fmt=d=>new Date(d*DAY).toLocaleDateString("id-ID",{day:"2-digit",month:"short",year:"numeric"});
const esc=s=>String(s).replace(/[&<>"]/g,c=>({"&":"&amp;","<":"&lt;",">":"&gt;",'"':"&quot;"}[c]));
const rp=n=>"Rp"+n.toLocaleString("id-ID");
function toast(t){const e=$("#toast");e.textContent=t;e.classList.add("show");clearTimeout(toast.t);toast.t=setTimeout(()=>e.classList.remove("show"),2400)}
const aktif2=k=>pinjam.filter(p=>p.kode===k&&!p.kembali).length;
const aktif=id=>pinjam.filter(p=>p.id===id&&!p.kembali).length;
const telat=p=>(p.kembali||today())-p.tgl-LAMA;

function dash(){
 const a=pinjam.filter(p=>!p.kembali), t=a.filter(p=>telat(p)>0);
 const nm=id=>(anggota.find(x=>x.id===id)||{nama:id}).nama, jd=k=>(buku.find(x=>x.kode===k)||{judul:k}).judul;
 const att=[...a].sort((x,y)=>x.tgl-y.tgl).map(p=>{const d=telat(p),s=-d;
  const st=d>0?`<span class="tag late">Telat ${d} hari, ${rp(d*DENDA)}</span>`:`<span class="tag out">${s?s+' hari lagi':'Jatuh tempo hari ini'}</span>`;
  return `<div class="item"><div><b>${esc(jd(p.kode))}</b><br><small>${esc(nm(p.id))}, tempo ${fmt(p.tgl+LAMA)}</small></div>${st}</div>`}).join("")||`<p>Tidak ada pinjaman aktif.</p>`;
 const stok=buku.map(b=>{const o=aktif2(b.kode),tot=b.stok+o,pc=tot?Math.round(b.stok/tot*100):0;
  return `<div class="item" style="display:block"><div style="display:flex;justify-content:space-between;gap:12px"><b>${esc(b.judul)}</b><small>${b.stok} dari ${tot} tersedia</small></div><div class="meter"><i class="${b.stok?'':'low'}" style="width:${pc}%"></i></div></div>`}).join("");
 const riw=[...pinjam].filter(p=>p.kembali).reverse().slice(0,4).map(p=>`<div class="item"><div><b>${esc(jd(p.kode))}</b><br><small>${esc(nm(p.id))}, kembali ${fmt(p.kembali)}</small></div><span class="tag ok">${p.denda?rp(p.denda):'Tepat waktu'}</span></div>`).join("")||`<p>Belum ada pengembalian.</p>`;
 return `<h2>Ringkasan</h2><div class="stats">
 <div class="stat"><b>${buku.length}</b><span>Judul buku</span></div>
 <div class="stat g"><b>${buku.reduce((s,b)=>s+b.stok,0)}</b><span>Stok tersedia</span></div>
 <div class="stat"><b>${anggota.length}</b><span>Anggota</span></div>
 <div class="stat w"><b>${a.length}</b><span>Sedang dipinjam</span></div>
 <div class="stat b"><b>${t.length}</b><span>Terlambat</span></div>
 <div class="stat b"><b>${rp(pinjam.reduce((s,p)=>s+p.denda,0)+t.reduce((s,p)=>s+telat(p)*DENDA,0))}</b><span>Denda berjalan dan terkumpul</span></div></div>
 <div class="dgrid">
  <section class="box"><h3>Perlu perhatian</h3><small>Pinjaman aktif, yang paling lama di atas</small>${att}</section>
  <section class="box"><h3>Ketersediaan buku</h3><small>Stok di rak dibanding total koleksi</small>${stok}</section>
 </div>
 <div class="dgrid">
  <section class="box"><h3>Pengembalian terakhir</h3><small>Empat transaksi terbaru</small>${riw}</section>
  <section class="box"><h3>Aturan peminjaman</h3><small>Berlaku untuk semua anggota</small>
   <div class="rules"><div><b>${MAKS} buku</b><span>Maksimal per anggota</span></div><div><b>${LAMA} hari</b><span>Lama pinjam</span></div><div><b>${rp(DENDA)}</b><span>Denda per hari</span></div></div></section>
 </div>`;
}
function bukuV(){
 const rows=buku.filter(b=>(b.judul+b.penulis).toLowerCase().includes(q.toLowerCase())).map(b=>`<tr>
 <td>${b.kode}</td><td>${esc(b.judul)}</td><td>${esc(b.penulis)}</td><td>${b.tahun}</td>
 <td><div class="stk"><button class="btn sm alt" data-stok="${b.kode}" data-n="-1" aria-label="Kurangi stok"${b.stok?'':' disabled'}>−</button>
 <span class="tag ${b.stok?'ok':'out'}">${b.stok?b.stok+' tersedia':'Habis'}</span>
 <button class="btn sm alt" data-stok="${b.kode}" data-n="1" aria-label="Tambah stok">+</button></div></td>
 <td class="act"><button class="btn sm alt" data-edit="${b.kode}">Edit</button> <button class="btn sm del" data-del-b="${b.kode}">Hapus</button></td></tr>`).join("")||`<tr><td colspan="6">Tidak ada buku yang cocok. Ubah kata kunci atau tambah buku baru.</td></tr>`;
 const e0=buku.find(b=>b.kode===edit);
 const v=k=>e0?` value="${esc(e0[k])}"`:"";
 return `<h2>${e0?'Edit buku':'Buku'}</h2>
 <form class="card" id="fb"><label>Kode<input name="kode" required size="6"${v('kode')}${e0?' readonly':''}></label>
 <label>Judul<input name="judul" required${v('judul')}></label><label>Penulis<input name="penulis" required${v('penulis')}></label>
 <label>Tahun<input name="tahun" type="number" required style="width:90px"${v('tahun')}></label>
 <label>Stok<input name="stok" type="number" min="0" required style="width:70px"${v('stok')}></label>
 <button class="btn">${e0?'Simpan perubahan':'Tambah buku'}</button>${e0?'<button type="button" class="btn alt" data-cancel="1">Batal</button>':''}</form>
 <div class="bar"><input id="q" placeholder="Cari judul atau penulis" value="${esc(q)}"></div>
 <div class="wrap"><table><tr><th>Kode</th><th>Judul</th><th>Penulis</th><th>Tahun</th><th>Stok</th><th></th></tr>${rows}</table></div>`;
}
function anggotaV(){
 const rows=anggota.map(a=>`<tr><td>${a.id}</td><td>${esc(a.nama)}</td><td>${esc(a.telp)}</td><td>${aktif(a.id)} / ${MAKS}</td>
 <td><button class="btn sm del" data-del-a="${a.id}">Hapus</button></td></tr>`).join("");
 return `<h2>Anggota</h2>
 <form class="card" id="fa"><label>ID<input name="id" required size="6"></label><label>Nama<input name="nama" required></label>
 <label>Telepon<input name="telp" required></label><button class="btn">Daftarkan anggota</button></form>
 <div class="wrap"><table><tr><th>ID</th><th>Nama</th><th>Telepon</th><th>Pinjaman aktif</th><th></th></tr>${rows}</table></div>`;
}
function pinjamV(){
 const opA=anggota.map(a=>`<option value="${a.id}">${a.id} – ${esc(a.nama)}</option>`).join("");
 const opB=buku.filter(b=>b.stok>0).map(b=>`<option value="${b.kode}">${b.kode} – ${esc(b.judul)}</option>`).join("");
 const rows=[...pinjam].reverse().map((p,i)=>{const idx=pinjam.length-1-i,d=telat(p);
 const st=p.kembali?`<span class="tag ok">Kembali${p.denda?' · '+rp(p.denda):''}</span>`:d>0?`<span class="tag late">Terlambat ${d} hari · ${rp(d*DENDA)}</span>`:`<span class="tag out">Dipinjam</span>`;
 const nm=(anggota.find(a=>a.id===p.id)||{nama:p.id}).nama, jd=(buku.find(b=>b.kode===p.kode)||{judul:p.kode}).judul;
 return `<tr><td>${esc(nm)}</td><td>${esc(jd)}</td><td>${fmt(p.tgl)}</td><td>${fmt(p.tgl+LAMA)}</td><td>${st}</td>
 <td>${p.kembali?'':`<button class="btn sm alt" data-ret="${idx}">Kembalikan</button>`}</td></tr>`}).join("");
 return `<h2>Peminjaman</h2>
 <form class="card" id="fp"><label>Anggota<select name="id" required>${opA}</select></label>
 <label>Buku<select name="kode" required>${opB}</select></label><button class="btn">Pinjamkan</button></form>
 <div class="wrap"><table><tr><th>Anggota</th><th>Buku</th><th>Dipinjam</th><th>Jatuh tempo</th><th>Status</th><th></th></tr>${rows}</table></div>`;
}
function render(){
 document.querySelectorAll("nav button").forEach(b=>b.setAttribute("aria-current",b.dataset.v===view));
 $("#main").innerHTML={dash,buku:bukuV,anggota:anggotaV,pinjam:pinjamV}[view]();
}
document.addEventListener("click",e=>{
 const t=e.target.closest("button");if(!t)return;
 if(t.dataset.v){view=t.dataset.v;edit=null;render()}
 if(t.dataset.edit){edit=t.dataset.edit;render();window.scrollTo(0,0)}
 if(t.dataset.cancel){edit=null;render()}
 if(t.dataset.stok)aksi("POST","/api/buku/"+encodeURIComponent(t.dataset.stok)+"/stok",{jumlah:+t.dataset.n});
 if(t.dataset.delB)aksi("DELETE","/api/buku/"+encodeURIComponent(t.dataset.delB));
 if(t.dataset.delA)aksi("DELETE","/api/anggota/"+encodeURIComponent(t.dataset.delA));
 if(t.dataset.ret!==undefined)aksi("POST","/api/kembali",{index:+t.dataset.ret});
});
document.addEventListener("input",e=>{if(e.target.id==="q"){q=e.target.value;const p=e.target.selectionStart;render();const n=document.querySelector("#q");n.focus();n.setSelectionRange(p,p)}});
document.addEventListener("submit",e=>{e.preventDefault();
 const f=Object.fromEntries(new FormData(e.target)),fid=e.target.getAttribute("id");
 if(fid==="fb"){f.tahun=+f.tahun;f.stok=+f.stok}
 if(fid==="fb"&&edit){  // mode edit: kirim PUT, keluar dari mode edit kalau berhasil
  aksi("PUT","/api/buku/"+encodeURIComponent(edit),f).then(r=>{if(r.ok){edit=null;render()}});
  return;
 }
 aksi("POST",{fb:"/api/buku",fa:"/api/anggota",fp:"/api/pinjam"}[fid],f);
});
muat();
