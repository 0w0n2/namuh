import React from 'react'

const TailwindTest: React.FC = () => {
  return (
    <div className="max-w-md mx-auto bg-white rounded-xl shadow-md overflow-hidden md:max-w-2xl m-4">
      <div className="md:flex">
        <div className="md:shrink-0">
          <div className="h-48 w-full object-cover md:h-full md:w-48 bg-gradient-to-r from-purple-400 via-pink-500 to-red-500"></div>
        </div>
        <div className="p-8">
          <div className="uppercase tracking-wide text-sm text-indigo-500 font-semibold">
            Tailwind CSS 테스트
          </div>
          <a href="#" className="block mt-1 text-lg leading-tight font-medium text-black hover:underline">
            반응형 카드 컴포넌트
          </a>
          <p className="mt-2 text-slate-500">
            이 카드는 Tailwind CSS의 다양한 유틸리티 클래스를 사용하여 만들어졌습니다.
            그라디언트, 그림자, 반응형 레이아웃 등이 모두 Tailwind CSS로 구현되었습니다.
          </p>
          <div className="mt-4 flex space-x-2">
            <button className="bg-blue-500 hover:bg-blue-700 text-white font-bold py-2 px-4 rounded">
              버튼 1
            </button>
            <button className="bg-green-500 hover:bg-green-700 text-white font-bold py-2 px-4 rounded">
              버튼 2
            </button>
          </div>
        </div>
      </div>
    </div>
  )
}

export default TailwindTest
